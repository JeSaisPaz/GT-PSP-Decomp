//! Windows: the helper starts in an AppContainer without capabilities (no network, none of the
//! user's files) inside a job object (memory, processor time, no further processes, ends with us).
//! If Windows refuses the AppContainer, the second attempt has the job object only and the helper
//! lowers itself to low integrity, so that it cannot change the user's files.

use std::ffi::{OsString, c_void};
use std::fs::File;
use std::io;
use std::mem::{size_of, zeroed};
use std::os::windows::ffi::OsStrExt;
use std::os::windows::io::{AsRawHandle, FromRawHandle, OwnedHandle};
use std::ptr::{null, null_mut};

use windows_sys::Win32::Foundation::{HANDLE, HANDLE_FLAG_INHERIT, SetHandleInformation};
use windows_sys::Win32::Security::Authorization::ConvertStringSidToSidW;
use windows_sys::Win32::Security::Isolation::{CreateAppContainerProfile, DeriveAppContainerSidFromAppContainerName};
use windows_sys::Win32::Security::{
    FreeSid, GetLengthSid, GetTokenInformation, PSID, SECURITY_ATTRIBUTES, SECURITY_CAPABILITIES, SID_AND_ATTRIBUTES,
    SetTokenInformation, TOKEN_ADJUST_DEFAULT, TOKEN_MANDATORY_LABEL, TOKEN_QUERY, TokenIntegrityLevel,
    TokenIsAppContainer,
};
use windows_sys::Win32::System::JobObjects::{
    AssignProcessToJobObject, CreateJobObjectW, JOB_OBJECT_LIMIT_ACTIVE_PROCESS,
    JOB_OBJECT_LIMIT_DIE_ON_UNHANDLED_EXCEPTION, JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE, JOB_OBJECT_LIMIT_PROCESS_MEMORY,
    JOB_OBJECT_LIMIT_PROCESS_TIME, JOBOBJECT_EXTENDED_LIMIT_INFORMATION, JobObjectExtendedLimitInformation,
    SetInformationJobObject,
};
use windows_sys::Win32::System::Pipes::CreatePipe;
use windows_sys::Win32::System::SystemServices::SE_GROUP_INTEGRITY;
use windows_sys::Win32::System::Threading::{
    CREATE_NO_WINDOW, CREATE_SUSPENDED, CreateProcessW, DeleteProcThreadAttributeList, EXTENDED_STARTUPINFO_PRESENT,
    GetCurrentProcess, GetExitCodeProcess, INFINITE, InitializeProcThreadAttributeList, OpenProcessToken,
    PROC_THREAD_ATTRIBUTE_HANDLE_LIST, PROC_THREAD_ATTRIBUTE_SECURITY_CAPABILITIES, PROCESS_INFORMATION, ResumeThread,
    STARTF_USESTDHANDLES, STARTUPINFOEXW, TerminateProcess, UpdateProcThreadAttribute, WaitForSingleObject,
};

use crate::{Confinement, Ended, Helper, Limits, PIPE, Pipes};

pub(crate) const ATTEMPTS: [bool; 2] = [true, false];

/// `ERROR_NOT_ENOUGH_QUOTA`: the exit code of a process the job stopped for its processor time.
const QUOTA: u32 = 1816;

pub(crate) struct Child {
    process: OwnedHandle,
    _job: OwnedHandle,
    pipes: Option<(File, File)>,
}

fn wide(text: impl Into<OsString>) -> Vec<u16> {
    text.into().encode_wide().chain([0]).collect()
}

fn check(ok: i32) -> io::Result<()> {
    if ok == 0 {
        Err(io::Error::last_os_error())
    } else {
        Ok(())
    }
}

/// A pipe whose one end (the helper's) can be inherited.
fn pipe(helper_reads: bool) -> io::Result<(OwnedHandle, OwnedHandle)> {
    let attributes = SECURITY_ATTRIBUTES {
        nLength: size_of::<SECURITY_ATTRIBUTES>() as u32,
        lpSecurityDescriptor: null_mut(),
        bInheritHandle: 1,
    };
    let (mut read, mut write): (HANDLE, HANDLE) = (null_mut(), null_mut());
    // SAFETY: both out pointers are valid; on success the handles are ours.
    unsafe {
        check(CreatePipe(&mut read, &mut write, &attributes, PIPE))?;
        let (read, write) = (OwnedHandle::from_raw_handle(read), OwnedHandle::from_raw_handle(write));
        let (theirs, ours) = if helper_reads { (read, write) } else { (write, read) };
        check(SetHandleInformation(ours.as_raw_handle(), HANDLE_FLAG_INHERIT, 0))?;
        Ok((theirs, ours))
    }
}

/// The AppContainer's identity; the profile is made once for this user.
fn container_sid(name: &str) -> io::Result<PSID> {
    let name = wide(name);
    let mut sid: PSID = null_mut();
    // SAFETY: strings are zero-terminated and `sid` is a valid out pointer.
    unsafe {
        if CreateAppContainerProfile(name.as_ptr(), name.as_ptr(), name.as_ptr(), null(), 0, &mut sid) < 0
            && DeriveAppContainerSidFromAppContainerName(name.as_ptr(), &mut sid) < 0
        {
            return Err(io::Error::other("no AppContainer"));
        }
    }
    Ok(sid)
}

fn job(limits: Limits) -> io::Result<OwnedHandle> {
    // SAFETY: the structure is plain data, all zero is a valid value, and it lives across the call.
    unsafe {
        let handle = CreateJobObjectW(null(), null());
        if handle.is_null() {
            return Err(io::Error::last_os_error());
        }
        let job = OwnedHandle::from_raw_handle(handle);
        let mut info: JOBOBJECT_EXTENDED_LIMIT_INFORMATION = zeroed();
        info.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_PROCESS_MEMORY
            | JOB_OBJECT_LIMIT_PROCESS_TIME
            | JOB_OBJECT_LIMIT_ACTIVE_PROCESS
            | JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
            | JOB_OBJECT_LIMIT_DIE_ON_UNHANDLED_EXCEPTION;
        info.BasicLimitInformation.ActiveProcessLimit = 1;
        // In steps of 100 nanoseconds.
        info.BasicLimitInformation.PerProcessUserTimeLimit = limits.time.as_secs().max(1) as i64 * 10_000_000;
        info.ProcessMemoryLimit = usize::try_from(limits.memory).unwrap_or(usize::MAX);
        check(SetInformationJobObject(
            handle,
            JobObjectExtendedLimitInformation,
            (&raw const info).cast(),
            size_of::<JOBOBJECT_EXTENDED_LIMIT_INFORMATION>() as u32,
        ))?;
        Ok(job)
    }
}

pub(crate) fn spawn(helper: &Helper, locked: bool, limits: Limits) -> io::Result<Child> {
    let mut line = OsString::from("\"");
    line.push(&helper.program);
    line.push(format!(
        "\" {} {} {}",
        helper.mode,
        limits.memory,
        limits.time.as_secs().max(1)
    ));
    let mut line = wide(line);
    let program = wide(helper.program.clone().into_os_string());

    let (their_input, input) = pipe(true)?;
    let (their_output, output) = pipe(false)?;
    let job = job(limits)?;
    let handles = [their_input.as_raw_handle(), their_output.as_raw_handle()];
    let sid = if locked {
        Some(container_sid(&helper.container)?)
    } else {
        None
    };
    let capabilities = SECURITY_CAPABILITIES {
        AppContainerSid: sid.unwrap_or(null_mut()),
        Capabilities: null_mut(),
        CapabilityCount: 0,
        Reserved: 0,
    };

    // SAFETY: every pointer handed to Windows (attribute list, capabilities, handle list, strings,
    // startup information) stays alive and unmoved until after `CreateProcessW`.
    let process = unsafe {
        let count = 1 + u32::from(locked);
        let mut size = 0;
        InitializeProcThreadAttributeList(null_mut(), count, 0, &mut size);
        let mut memory = vec![0u64; size.div_ceil(8)];
        let list = memory.as_mut_ptr().cast::<c_void>();
        check(InitializeProcThreadAttributeList(list, count, 0, &mut size))?;
        let set = |what: u32, value: *const c_void, size: usize| {
            check(UpdateProcThreadAttribute(
                list,
                0,
                what as usize,
                value,
                size,
                null_mut(),
                null(),
            ))
        };
        let mut ready = set(
            PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
            handles.as_ptr().cast(),
            size_of_val(&handles),
        );
        if locked {
            ready = ready.and_then(|()| {
                set(
                    PROC_THREAD_ATTRIBUTE_SECURITY_CAPABILITIES,
                    (&raw const capabilities).cast(),
                    size_of::<SECURITY_CAPABILITIES>(),
                )
            });
        }
        let mut startup: STARTUPINFOEXW = zeroed();
        startup.StartupInfo.cb = size_of::<STARTUPINFOEXW>() as u32;
        startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        startup.StartupInfo.hStdInput = handles[0];
        startup.StartupInfo.hStdOutput = handles[1];
        startup.lpAttributeList = list;
        let mut process: PROCESS_INFORMATION = zeroed();
        let started = ready.and_then(|()| {
            check(CreateProcessW(
                program.as_ptr(),
                line.as_mut_ptr(),
                null(),
                null(),
                1,
                EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED | CREATE_NO_WINDOW,
                null(),
                null(),
                &startup.StartupInfo,
                &mut process,
            ))
        });
        DeleteProcThreadAttributeList(list);
        if let Some(sid) = sid {
            FreeSid(sid);
        }
        started?;
        let thread = OwnedHandle::from_raw_handle(process.hThread);
        let process = OwnedHandle::from_raw_handle(process.hProcess);
        // Suspended until it is in the job: it never runs without its limits.
        let held = check(AssignProcessToJobObject(job.as_raw_handle(), process.as_raw_handle()));
        if let Err(e) = held {
            TerminateProcess(process.as_raw_handle(), 1);
            return Err(e);
        }
        ResumeThread(thread.as_raw_handle());
        process
    };
    Ok(Child {
        process,
        _job: job,
        pipes: Some((File::from(input), File::from(output))),
    })
}

impl Child {
    pub(crate) fn pipes(&mut self) -> Pipes {
        let (input, output) = self.pipes.take().expect("taken once");
        (Box::new(input), Box::new(output))
    }

    pub(crate) fn kill(&mut self) {
        // SAFETY: the handle is ours and open.
        unsafe { TerminateProcess(self.process.as_raw_handle(), 1) };
    }

    pub(crate) fn wait(&mut self) -> Ended {
        let mut code = 0;
        // SAFETY: the handle is ours and open; `code` is a valid out pointer.
        unsafe {
            WaitForSingleObject(self.process.as_raw_handle(), INFINITE);
            GetExitCodeProcess(self.process.as_raw_handle(), &mut code);
        }
        if code == QUOTA { Ended::OutOfTime } else { Ended::Other }
    }
}

/// Called by the helper: the job object's limits are already set by the program that started it.
pub(crate) fn lock(_memory: u64, _cpu_seconds: u64) -> Confinement {
    let mut token: HANDLE = null_mut();
    // SAFETY: `token` is a valid out pointer; the pseudo handle of this process needs no closing.
    if unsafe { OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY | TOKEN_ADJUST_DEFAULT, &mut token) } == 0 {
        return Confinement {
            files: false,
            network: false,
        };
    }
    // SAFETY: the handle was just opened for us.
    let token = unsafe { OwnedHandle::from_raw_handle(token) };
    let (mut contained, mut length) = (0u32, 0u32);
    // SAFETY: the out buffer is a u32 and its size is given.
    let asked = unsafe {
        GetTokenInformation(
            token.as_raw_handle(),
            TokenIsAppContainer,
            (&raw mut contained).cast(),
            4,
            &mut length,
        )
    };
    let contained = asked != 0 && contained != 0;
    if !contained {
        lower_integrity(token.as_raw_handle());
    }
    Confinement {
        files: contained,
        network: contained,
    }
}

fn lower_integrity(token: HANDLE) {
    let low = wide("S-1-16-4096");
    let mut sid: PSID = null_mut();
    // SAFETY: the SID made here lives until the process ends (it is tiny and made once), and the
    // label points at it.
    unsafe {
        if ConvertStringSidToSidW(low.as_ptr(), &mut sid) == 0 {
            return;
        }
        let label = TOKEN_MANDATORY_LABEL {
            Label: SID_AND_ATTRIBUTES {
                Sid: sid,
                Attributes: SE_GROUP_INTEGRITY as u32,
            },
        };
        let size = size_of::<TOKEN_MANDATORY_LABEL>() as u32 + GetLengthSid(sid);
        SetTokenInformation(token, TokenIntegrityLevel, (&raw const label).cast(), size);
    }
}
