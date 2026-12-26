#!/usr/bin/env python3
"""Native x64 HLE import table and shims.

  table  Builds tools/native/imports.json, the single source of truth for the 329 EBOOT imports:
         slot (= ELF import-stub scan order = HLE import slot), library, NID, trace name, stub VA,
         and a C signature. Inputs: tools/trace/imports.json (the import list the recompiled
         build and trace tooling already use), the prototype list below, tools/trace/argc.json
         as the arity fallback for undocumented NIDs.
  shims  Emits, from imports.json, gt_native_imports.h (declarations) and gt_native_shims.c: one
         C function gen_callee_<stub_va> per import that packs its arguments into the PSP argument
         registers (a0..t3; 64-bit values in an even-aligned pair) and calls
         gt_native_import_call(slot, regs, n), which runs the registered HLE function
         (runtime/native/native_host.cpp). Also emits the slot table gt_native_imports[].

Parameter/return types: s32 u32 s64 u64 (scalars), ptr / cptr (void * / const void *),
cstr (const char *), fnptr (u32 code address: a native function address or a guest VA, normalised
to the guest VA by gt_native_code_to_guest so HLE state and traces stay guest addresses), void.
"""
import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOAD_BASE = 0x08804000

# PSP SDK prototypes (pspsdk headers; sceSas/sceMp3/scePsmf/sceMpeg/libfont as the HLE reads them).
# Names are the trace names from tools/trace/imports.json; undocumented NIDs keep that name.
SDK = """
# IoFileMgrForUser
s32 sceIoMkdir(cstr dir, u32 mode)
s32 sceIoWrite(s32 fd, cptr data, u32 size)
s32 sceIoDevctl(cstr dev, u32 cmd, ptr indata, s32 inlen, ptr outdata, s32 outlen)
s32 sceIoIoctl(s32 fd, u32 cmd, ptr indata, s32 inlen, ptr outdata, s32 outlen)
s32 sceIoRead(s32 fd, ptr data, u32 size)
s32 sceIoRename(cstr oldname, cstr newname)
s32 sceIoClose(s32 fd)
s32 sceIoGetstat(cstr file, ptr stat)
s32 sceIoDopen(cstr dirname)
s32 sceIoDread(s32 fd, ptr dir)
s32 sceIoDclose(s32 fd)
s32 sceIoRemove(cstr file)
s32 sceIoOpen(cstr file, s32 flags, u32 mode)
s32 sceIoRmdir(cstr path)
s64 sceIoLseek(s32 fd, s64 offset, s32 whence)
# Kernel_Library
u32 sceKernelCpuSuspendIntr(void)
s32 sceKernelTryLockLwMutex(ptr workarea, s32 count)
s32 sceKernelUnlockLwMutex(ptr workarea, s32 count)
s32 sceKernelLockLwMutexCB(ptr workarea, s32 count, ptr timeout)
void sceKernelCpuResumeIntr(u32 flags)
s32 sceKernelLockLwMutex(ptr workarea, s32 count, ptr timeout)
# LoadExecForUser
void sceKernelExitGame(void)
s32 sceKernelRegisterExitCallback(s32 cbid)
# ModuleMgrForUser (0x8f2df740 = sceKernelStopUnloadSelfModuleWithStatus)
s32 sceKernelUnloadModule(s32 modid)
s32 sceKernelStopModule(s32 modid, u32 argsize, ptr argp, ptr status, ptr option)
s32 sceKernelGetModuleIdByAddress(fnptr addr)
s32 sceKernelGetModuleId(void)
s32 sceKernelStartModule(s32 modid, u32 argsize, ptr argp, ptr status, ptr option)
s32 sceKernelGetModuleIdList(ptr readbuf, s32 readbufsize, ptr idcount)
s32 sceKernelQueryModuleInfo(s32 modid, ptr info)
s32 sceKernelLoadModule(cstr path, s32 flags, ptr option)
s32 ModuleMgrForUser_0x8f2df740(s32 exitcode, u32 argsize, ptr argp, ptr status, ptr option)
# SysMemUserForUser (0xfe707fdf AllocMemoryBlock, 0x50f61d8a FreeMemoryBlock,
# 0x91de343c SetCompiledSdkVersion500_505, 0xdb83a952 GetMemoryBlockAddr)
u32 sceKernelTotalFreeMemSize(void)
s32 SysMemUserForUser_0xfe707fdf(cstr name, u32 type, u32 size, ptr params)
s32 SysMemUserForUser_0x50f61d8a(s32 uid)
s32 SysMemUserForUser_0x91de343c(u32 version)
u32 sceKernelMaxFreeMemSize(void)
s32 SysMemUserForUser_0xdb83a952(s32 uid, ptr addr)
s32 sceKernelSetCompilerVersion(s32 version)
s32 sceKernelPrintf(cstr format, ...)
s32 sceKernelAllocPartitionMemory(s32 partition, cstr name, s32 type, u32 size, ptr addr)
ptr sceKernelGetBlockHeadAddr(s32 blockid)
s32 sceKernelFreePartitionMemory(s32 blockid)
# ThreadManForUser
s32 sceKernelCreateFpl(cstr name, s32 part, s32 attr, u32 size, u32 blocks, ptr opt)
s32 sceKernelDelayThread(u32 delay)
s32 sceKernelWakeupThread(s32 thid)
s32 sceKernelCreateSema(cstr name, u32 attr, s32 initval, s32 maxval, ptr option)
s32 sceKernelSetEventFlag(s32 evid, u32 bits)
s32 sceKernelCreateCallback(cstr name, fnptr func, ptr arg)
s32 sceKernelChangeCurrentThreadAttr(s32 unknown, u32 attr)
s32 sceKernelDeleteFpl(s32 uid)
s32 sceKernelDeleteCallback(s32 cb)
s32 sceKernelDeleteEventFlag(s32 evid)
s32 sceKernelStartThread(s32 thid, u32 arglen, ptr argp)
s32 sceKernelWaitThreadEnd(s32 thid, ptr timeout)
s32 sceKernelDeleteSema(s32 semaid)
s32 sceKernelGetThreadId(void)
s32 sceKernelCheckCallback(void)
u32 sceKernelGetSystemTimeLow(void)
s32 sceKernelTerminateDeleteThread(s32 thid)
s32 sceKernelSignalSema(s32 semaid, s32 signal)
s32 sceKernelWaitEventFlag(s32 evid, u32 bits, u32 wait, ptr outbits, ptr timeout)
s32 sceKernelCreateThread(cstr name, fnptr entry, s32 initpriority, s32 stacksize, u32 attr, ptr option)
s32 sceKernelWaitSema(s32 semaid, s32 signal, ptr timeout)
s32 sceKernelGetThreadStackFreeSize(s32 thid)
s32 sceKernelCreateEventFlag(cstr name, s32 attr, s32 bits, ptr opt)
s32 sceKernelDeleteLwMutex(ptr workarea)
s32 sceKernelTryAllocateFpl(s32 uid, ptr data)
s32 sceKernelSetAlarm(u32 clock, fnptr handler, ptr common)
s32 sceKernelChangeThreadPriority(s32 thid, s32 priority)
s32 sceKernelResumeThread(s32 thid)
s32 sceKernelCancelAlarm(s32 alarmid)
s32 sceKernelExitDeleteThread(s32 status)
s32 sceKernelSleepThreadCB(void)
s64 sceKernelGetSystemTimeWide(void)
s32 sceKernelReferThreadStatus(s32 thid, ptr info)
s32 sceKernelGetThreadCurrentPriority(void)
s32 sceKernelSuspendThread(s32 thid)
s32 sceKernelSleepThread(void)
s32 sceKernelDeleteThread(s32 thid)
s32 sceKernelExitThread(s32 status)
s32 sceKernelCreateLwMutex(ptr workarea, cstr name, u32 attr, s32 count, ptr option)
s32 sceKernelDeleteMutex(s32 mutexid)
s32 sceKernelUnlockMutex(s32 mutexid, s32 count)
s32 sceKernelLockMutex(s32 mutexid, s32 count, ptr timeout)
s32 sceKernelCreateMutex(cstr name, u32 attr, s32 initcount, ptr option)
# UtilsForUser
void sceKernelDcacheWritebackAll(void)
void sceKernelDcacheWritebackInvalidateAll(void)
void sceKernelDcacheInvalidateRange(cptr p, u32 size)
void sceKernelDcacheWritebackInvalidateRange(cptr p, u32 size)
void sceKernelDcacheWritebackRange(cptr p, u32 size)
s32 sceKernelLibcGettimeofday(ptr tp, ptr tzp)
u32 sceKernelLibcClock(void)
u32 sceKernelLibcTime(ptr t)
# sceSuspendForUser, sceImpose, sceUsb
s32 sceKernelPowerTick(s32 type)
s32 sceImposeSetLanguageMode(s32 language, s32 button)
s32 sceUsbActivate(u32 pid)
s32 sceUsbStart(cstr driver, s32 size, ptr args)
s32 sceUsbStop(cstr driver, s32 size, ptr args)
s32 sceUsbDeactivate(u32 pid)
# sceUtility (the dialog Update/Shutdown calls return int on hardware)
s32 sceUtilityLoadModule(s32 module)
s32 sceUtilityMsgDialogInitStart(ptr params)
s32 sceUtilityGetSystemParamString(s32 id, ptr str, s32 len)
s32 sceUtilityMsgDialogAbort(void)
s32 sceUtilityNetconfInitStart(ptr data)
s32 sceUtilitySavedataInitStart(ptr params)
s32 sceUtilityNetconfGetStatus(void)
s32 sceUtilityMsgDialogShutdownStart(void)
s32 sceUtilitySavedataGetStatus(void)
s32 sceUtilityNetconfUpdate(s32 n)
s32 sceUtilityMsgDialogUpdate(s32 n)
s32 sceUtilitySavedataShutdownStart(void)
s32 sceUtilityMsgDialogGetStatus(void)
s32 sceUtilityGetSystemParamInt(s32 id, ptr value)
s32 sceUtilitySavedataUpdate(s32 n)
s32 sceUtilityUnloadModule(s32 module)
s32 sceUtilityNetconfShutdownStart(void)
# scePower (0xebd177d6 = scePowerSetClockFrequency), sceWlanDrv, sceHprm
s32 scePowerRegisterCallback(s32 slot, s32 cbid)
s32 scePowerUnregisterCallback(s32 slot)
s32 scePower_0xebd177d6(s32 pllfreq, s32 cpufreq, s32 busfreq)
s32 scePowerGetCpuClockFrequencyInt(void)
s32 sceWlanGetEtherAddr(ptr etheraddr)
s32 sceWlanGetSwitchState(void)
s32 sceHprmIsHeadphoneExist(void)
# sceNet, sceNetInet, sceNetApctl
s32 sceNetTerm(void)
s32 sceNetInit(s32 poolsize, s32 calloutprio, s32 calloutstack, s32 netintrprio, s32 netintrstack)
s32 sceNetInetInit(void)
s32 sceNetInetTerm(void)
s32 sceNetApctlGetInfo(s32 code, ptr info)
s32 sceNetApctlDelHandler(s32 handlerid)
s32 sceNetApctlGetState(ptr state)
s32 sceNetApctlAddHandler(fnptr handler, ptr arg)
s32 sceNetApctlTerm(void)
s32 sceNetApctlInit(s32 stacksize, s32 initpriority)
# sceNetAdhoc
s32 sceNetAdhocPtpClose(s32 id, s32 unk)
s32 sceNetAdhocPtpSend(s32 id, cptr data, ptr datasize, u32 timeout, s32 nonblock)
s32 sceNetAdhocPdpCreate(ptr mac, u32 port, u32 bufsize, s32 unk)
s32 sceNetAdhocPollSocket(ptr sds, s32 nsds, u32 timeout, s32 nonblock)
s32 sceNetAdhocPdpDelete(s32 id, s32 unk)
s32 sceNetAdhocPtpOpen(ptr srcmac, u32 srcport, ptr destmac, u32 destport, u32 bufsize, u32 delay, s32 count, s32 unk)
s32 sceNetAdhocPtpRecv(s32 id, ptr data, ptr datasize, u32 timeout, s32 nonblock)
s32 sceNetAdhocPtpAccept(s32 id, ptr mac, ptr port, u32 timeout, s32 nonblock)
s32 sceNetAdhocTerm(void)
s32 sceNetAdhocPdpSend(s32 id, ptr destmac, u32 port, cptr data, u32 len, u32 timeout, s32 nonblock)
s32 sceNetAdhocPdpRecv(s32 id, ptr srcmac, ptr port, ptr data, ptr datalength, u32 timeout, s32 nonblock)
s32 sceNetAdhocPtpListen(ptr srcmac, u32 srcport, u32 bufsize, u32 delay, s32 count, s32 queue, s32 unk)
s32 sceNetAdhocInit(void)
s32 sceNetAdhocPtpConnect(s32 id, u32 timeout, s32 nonblock)
# sceNetAdhocctl
s32 sceNetAdhocctlScan(void)
s32 sceNetAdhocctlAddHandler(fnptr handler, ptr arg)
s32 sceNetAdhocctlDisconnect(void)
s32 sceNetAdhocctlJoin(ptr scaninfo)
s32 sceNetAdhocctlDelHandler(s32 id)
s32 sceNetAdhocctlGetState(ptr event)
s32 sceNetAdhocctlGetScanInfo(ptr length, ptr buf)
s32 sceNetAdhocctlGetNameByAddr(ptr mac, ptr nickname)
s32 sceNetAdhocctlTerm(void)
s32 sceNetAdhocctlGetParameter(ptr params)
s32 sceNetAdhocctlInit(s32 stacksize, s32 priority, ptr product)
# sceNetAdhocMatching (Create's 9th argument is passed on the guest stack)
s32 sceNetAdhocMatchingInit(s32 memsize)
s32 sceNetAdhocMatchingStop(s32 matchingid)
s32 sceNetAdhocMatchingSelectTarget(s32 matchingid, ptr mac, s32 optlen, ptr optdata)
s32 sceNetAdhocMatchingTerm(void)
s32 sceNetAdhocMatchingCancelTargetWithOpt(s32 matchingid, ptr mac, s32 optlen, ptr optdata)
s32 sceNetAdhocMatchingStart(s32 matchingid, s32 evthpri, s32 evthstack, s32 inthpri, s32 inthstack, s32 optlen, ptr optdata)
s32 sceNetAdhocMatchingGetMembers(s32 matchingid, ptr length, ptr buf)
s32 sceNetAdhocMatchingCreate(s32 mode, s32 maxnum, u32 port, s32 rxbuflen, u32 hellointerval, u32 keepaliveinterval, s32 initcount, u32 rexmtinterval, fnptr callback)
s32 sceNetAdhocMatchingCancelTarget(s32 matchingid, ptr mac)
s32 sceNetAdhocMatchingDelete(s32 matchingid)
s32 sceNetAdhocMatchingSendData(s32 matchingid, ptr mac, s32 datalen, ptr data)
# sceGe_user, sceDisplay, InterruptManager, StdioForUser
s32 sceGeListSync(s32 qid, s32 synctype)
s32 sceGeUnsetCallback(s32 cbid)
u32 sceGeEdramGetSize(void)
s32 sceGeSetCallback(ptr cb)
s32 sceGeListEnQueue(cptr list, cptr stall, s32 cbid, ptr arg)
s32 sceGeDrawSync(s32 synctype)
ptr sceGeEdramGetAddr(void)
s32 sceDisplaySetMode(s32 mode, s32 width, s32 height)
s32 sceDisplaySetFrameBuf(cptr topaddr, s32 bufferwidth, s32 pixelformat, s32 sync)
s32 sceDisplayWaitVblank(void)
s32 sceDisplayWaitVblankStartCB(void)
s32 sceKernelRegisterSubIntrHandler(s32 intno, s32 no, fnptr handler, ptr arg)
s32 sceKernelReleaseSubIntrHandler(s32 intno, s32 no)
s32 sceKernelEnableSubIntr(s32 intno, s32 no)
s32 sceKernelStdin(void)
s32 sceKernelStdout(void)
s32 sceKernelStderr(void)
# sceAudio
s32 sceAudioOutput2Reserve(s32 samplecount)
s32 sceAudioOutput2OutputBlocking(s32 vol, cptr buf)
s32 sceAudioOutput2Release(void)
s32 sceAudioOutputBlocking(s32 channel, s32 vol, cptr buf)
s32 sceAudioOutputPannedBlocking(s32 channel, s32 leftvol, s32 rightvol, cptr buf)
s32 sceAudioChReserve(s32 channel, s32 samplecount, s32 format)
s32 sceAudioChRelease(s32 channel)
s32 sceAudioChangeChannelConfig(s32 channel, s32 format)
s32 sceAudioGetChannelRestLength(s32 channel)
s32 sceAudioChangeChannelVolume(s32 channel, s32 leftvol, s32 rightvol)
s32 sceAudioSetChannelDataLen(s32 channel, s32 samplecount)
s32 sceAudioOutputPanned(s32 channel, s32 leftvol, s32 rightvol, cptr buf)
# sceSasCore (core = guest SasCore work area)
s32 __sceSasSetADSR(ptr core, s32 voice, s32 flag, s32 attack, s32 decay, s32 sustain, s32 release)
s32 __sceSasGetAllEnvelopeHeights(ptr core, ptr heights)
s32 __sceSasRevParam(ptr core, s32 delay, s32 feedback)
s32 __sceSasGetPauseFlag(ptr core)
s32 __sceSasRevType(ptr core, s32 type)
s32 __sceSasInit(ptr core, s32 grainsize, s32 maxvoices, s32 outputmode, s32 samplerate)
s32 __sceSasSetVolume(ptr core, s32 voice, s32 leftvol, s32 rightvol, s32 effectleftvol, s32 effectrightvol)
s32 __sceSasCoreWithMix(ptr core, ptr inout, s32 leftvol, s32 rightvol)
s32 __sceSasSetSL(ptr core, s32 voice, s32 level)
s32 __sceSasGetEndFlag(ptr core)
s32 __sceSasGetEnvelopeHeight(ptr core, s32 voice)
s32 __sceSasSetKeyOn(ptr core, s32 voice)
s32 __sceSasSetPause(ptr core, s32 voicebit, s32 pause)
s32 __sceSasSetVoice(ptr core, s32 voice, cptr vag, s32 size, s32 loop)
s32 __sceSasSetADSRmode(ptr core, s32 voice, s32 flag, s32 attack, s32 decay, s32 sustain, s32 release)
s32 __sceSasSetKeyOff(ptr core, s32 voice)
s32 __sceSasCore(ptr core, ptr out)
s32 __sceSasSetPitch(ptr core, s32 voice, s32 pitch)
s32 __sceSasSetNoise(ptr core, s32 voice, s32 freq)
s32 __sceSasGetGrain(ptr core)
s32 __sceSasSetSimpleADSR(ptr core, s32 voice, u32 env1, u32 env2)
s32 __sceSasSetGrain(ptr core, s32 grain)
s32 __sceSasRevEVOL(ptr core, s32 leftvol, s32 rightvol)
s32 __sceSasGetOutputmode(ptr core)
s32 __sceSasSetVoicePCM(ptr core, s32 voice, cptr pcm, s32 size, s32 loop)
s32 __sceSasSetOutputmode(ptr core, s32 outputmode)
s32 __sceSasRevVON(ptr core, s32 dry, s32 wet)
# sceAtrac3plus
s32 sceAtracSetData(s32 atracid, ptr buf, u32 bufsize)
s32 sceAtracReinit(s32 at3count, s32 at3pluscount)
s32 sceAtracGetNextSample(s32 atracid, ptr outn)
s32 sceAtracGetStreamDataInfo(s32 atracid, ptr writeptr, ptr availablebytes, ptr readoffset)
s32 sceAtracReleaseAtracID(s32 atracid)
s32 sceAtracDecodeData(s32 atracid, ptr outsamples, ptr outn, ptr outend, ptr outremainframe)
s32 sceAtracGetAtracID(u32 codectype)
s32 sceAtracSetDataAndGetID(ptr buf, u32 bufsize)
s32 sceAtracAddStreamData(s32 atracid, u32 bytestoadd)
s32 sceAtracSetLoopNum(s32 atracid, s32 nloops)
s32 sceAtracGetRemainFrame(s32 atracid, ptr outremainframe)
s32 sceAtracGetSoundSample(s32 atracid, ptr outendsample, ptr outloopstartsample, ptr outloopendsample)
s32 sceAtracGetMaxSample(s32 atracid, ptr outmax)
s32 sceAtracIsSecondBufferNeeded(s32 atracid)
# sceMp3
s32 sceMp3ReserveMp3Handle(ptr args)
s32 sceMp3NotifyAddStreamData(s32 handle, s32 size)
s32 sceMp3InitResource(void)
s32 sceMp3TermResource(void)
s32 sceMp3SetLoopNum(s32 handle, s32 loop)
s32 sceMp3Init(s32 handle)
s32 sceMp3GetMaxOutputSample(s32 handle)
s32 sceMp3GetSamplingRate(s32 handle)
s32 sceMp3GetInfoToAddStreamData(s32 handle, ptr dst, ptr towrite, ptr srcpos)
s32 sceMp3Decode(s32 handle, ptr outpcm)
s32 sceMp3CheckStreamDataNeeded(s32 handle)
s32 sceMp3ReleaseMp3Handle(s32 handle)
# scePsmf (psmf = guest PSMF work area)
s32 scePsmfGetVideoInfo(ptr psmf, ptr videoinfo)
s32 scePsmfVerifyPsmf(cptr data)
s32 scePsmfSpecifyStream(ptr psmf, s32 streamnum)
s32 scePsmfQueryStreamOffset(cptr buffer, ptr offset)
s32 scePsmfGetNumberOfSpecificStreams(ptr psmf, s32 streamtype)
s32 scePsmfGetPresentationStartTime(ptr psmf, ptr starttime)
s32 scePsmfGetEPWithTimestamp(ptr psmf, u32 ts, ptr entry)
s32 scePsmfQueryStreamSize(cptr buffer, ptr size)
s32 scePsmfCheckEPmap(ptr psmf)
s32 scePsmfGetPresentationEndTime(ptr psmf, ptr endtime)
s32 scePsmfSetPsmf(ptr psmf, cptr data)
s32 scePsmfGetCurrentStreamType(ptr psmf, ptr type, ptr channel)
s32 scePsmfGetPsmfVersion(ptr psmf)
# sceMpeg (mpeg = SceMpeg *, stream = SceMpegStream *)
s32 sceMpegAvcDecode(ptr mpeg, ptr au, s32 framewidth, ptr buffer, ptr init)
s32 sceMpegRingbufferDestruct(ptr ringbuffer)
s32 sceMpegInitAu(ptr mpeg, ptr esbuffer, ptr au)
s32 sceMpegQueryStreamOffset(ptr mpeg, cptr buffer, ptr offset)
s32 sceMpegRingbufferConstruct(ptr ringbuffer, s32 packets, ptr data, s32 size, fnptr callback, ptr cbarg)
ptr sceMpegRegistStream(ptr mpeg, s32 streamid, s32 unk)
s32 sceMpegAvcDecodeFlush(ptr mpeg)
s32 sceMpegUnRegistStream(ptr mpeg, ptr stream)
s32 sceMpegDelete(ptr mpeg)
s32 sceMpegQueryStreamSize(cptr buffer, ptr size)
s32 sceMpegInit(void)
s32 sceMpegAtracDecode(ptr mpeg, ptr au, ptr buffer, s32 init)
s32 sceMpegFinish(void)
s32 sceMpegGetPcmAu(ptr mpeg, ptr stream, ptr au, ptr attr)
s32 sceMpegAvcDecodeMode(ptr mpeg, ptr mode)
ptr sceMpegMallocAvcEsBuf(ptr mpeg)
s32 sceMpegRingbufferPut(ptr ringbuffer, s32 numpackets, s32 available)
s32 sceMpegRingbufferAvailableSize(ptr ringbuffer)
s32 sceMpegQueryPcmEsSize(ptr mpeg, ptr essize, ptr outsize)
s32 sceMpegQueryMemSize(s32 mode)
s32 sceMpegFreeAvcEsBuf(ptr mpeg, ptr esbuf)
s32 sceMpegRingbufferQueryMemSize(s32 packets)
s32 sceMpegCreate(ptr mpeg, ptr data, s32 size, ptr ringbuffer, s32 framewidth, s32 unk1, s32 unk2)
s32 sceMpegGetAtracAu(ptr mpeg, ptr stream, ptr au, ptr attr)
s32 sceMpegQueryAtracEsSize(ptr mpeg, ptr essize, ptr outsize)
s32 sceMpegGetAvcAu(ptr mpeg, ptr stream, ptr au, ptr attr)
# scePspNpDrm_user, sceUmdUser, sceCtrl
s32 sceNpDrmEdataSetupKey(s32 edatafd)
s32 sceNpDrmSetLicenseeKey(cptr npdrmkey)
s32 sceUmdGetDiscInfo(ptr info)
s32 sceUmdCheckMedium(void)
s32 sceUmdCancelWaitDriveStat(void)
s32 sceUmdGetDriveStat(void)
s32 sceUmdReplaceProhibit(void)
s32 sceUmdWaitDriveStat(s32 stat)
s32 sceUmdRegisterUMDCallBack(s32 cbid)
s32 sceUmdUnRegisterUMDCallBack(s32 cbid)
s32 sceUmdActivate(s32 unit, cstr drive)
s32 sceCtrlSetSamplingMode(s32 mode)
s32 sceCtrlReadBufferPositive(ptr paddata, s32 count)
s32 sceCtrlSetSamplingCycle(s32 cycle)
# sceRtc
s32 sceRtcConvertUtcToLocalTime(cptr tickutc, ptr ticklocal)
s32 sceRtcGetCurrentTick(ptr tick)
s32 sceRtcSetTick(ptr date, cptr tick)
s32 sceRtcGetCurrentClockLocalTime(ptr time)
# sceLibFont (library and font handles are opaque words)
s32 sceFontFlush(u32 fonthandle)
s32 sceFontFindOptimumFont(u32 libhandle, ptr fontstyle, ptr errorcode)
s32 sceFontGetFontInfo(u32 fonthandle, ptr fontinfo)
s32 sceFontClose(u32 fonthandle)
s32 sceFontDoneLib(u32 libhandle)
u32 sceFontOpenUserFile(u32 libhandle, cstr filename, s32 mode, ptr errorcode)
u32 sceFontNewLib(ptr params, ptr errorcode)
u32 sceFontOpen(u32 libhandle, s32 index, s32 mode, ptr errorcode)
s32 sceFontGetCharGlyphImage_Clip(u32 fonthandle, u32 charcode, ptr glyphimage, s32 clipx, s32 clipy, s32 clipwidth, s32 clipheight)
s32 sceFontGetCharInfo(u32 fonthandle, u32 charcode, ptr charinfo)
s32 sceFontSetAltCharacterCode(u32 libhandle, u32 charcode)
"""

# Taken from this repository's HLE where it disagrees with the SDK name's usual signature.
HLE = """
# runtime/hle/rtc.cpp: 0x011f03c1 stores the 64-bit tick through a0 and returns 0
s32 sceRtcGetAccumulativeTime(ptr tick)
"""

SCALARS = {"s32", "u32", "s64", "u64"}
PARAM_TYPES = SCALARS | {"ptr", "cptr", "cstr", "fnptr"}
RET_TYPES = SCALARS | {"ptr", "void"}
C_TYPE = {"s32": "s32", "u32": "u32", "s64": "s64", "u64": "u64", "ptr": "void *", "cptr": "const void *",
          "cstr": "const char *", "fnptr": "u32", "void": "void"}
PROTO_RE = re.compile(r"^(\w+)\s+(\w+)\((.*)\)$")


def parse_protos(text, source):
    out = {}
    for line in text.splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        m = PROTO_RE.match(line)
        if not m:
            sys.exit(f"bad prototype line: {line}")
        ret, name, args = m.groups()
        if ret not in RET_TYPES:
            sys.exit(f"{name}: bad return type {ret}")
        params, variadic = [], False
        if args.strip() != "void":
            for a in (x.strip() for x in args.split(",")):
                if a == "...":
                    variadic = True
                    continue
                ptype, pname = a.split()
                if ptype not in PARAM_TYPES:
                    sys.exit(f"{name}: bad parameter type {ptype}")
                params.append({"name": pname, "type": ptype})
        if name in out:
            sys.exit(f"duplicate prototype {name}")
        out[name] = {"ret": ret, "params": params, "variadic": variadic, "source": source}
    return out


def assign_registers(params):
    """PSP EABI as the HLE reads it: a0..t3 (8 words); a 64-bit value takes the next even pair."""
    slots, reg = [], 0
    for p in params:
        if p["type"] in ("s64", "u64"):
            reg += reg & 1
            slots.append((reg, 2))
            reg += 2
        else:
            slots.append((reg, 1))
            reg += 1
    return slots


def c_decl(ctype, name):
    return f"{ctype}{name}" if ctype.endswith("*") else f"{ctype} {name}"


def c_prototype(e):
    params = ", ".join(c_decl(C_TYPE[p["type"]], p["name"]) for p in e["params"])
    if e["variadic"]:
        params = params + ", ..." if params else "..."
    return f"{c_decl(C_TYPE[e['ret']], e['symbol'])}({params or 'void'})"


def build_table(args):
    imports = json.loads(Path(args.imports).read_text())
    argc = json.loads(Path(args.argc).read_text())
    protos = parse_protos(SDK, "sdk")
    for name, p in parse_protos(HLE, "hle").items():
        if name in protos:
            sys.exit(f"{name} in both SDK and HLE lists")
        protos[name] = p
    used, rows = set(), []
    for slot, imp in enumerate(imports):
        name = imp["name"]
        proto = protos.get(name)
        if proto is None:
            if name not in argc:
                sys.exit(f"no prototype and no trace argc for {name}")
            proto = {"ret": "s32", "params": [{"name": f"a{i}", "type": "u32"} for i in range(argc[name])],
                     "variadic": False, "source": "trace-argc"}
        used.add(name)
        stub = int(imp["stub_va"])
        row = {"slot": slot, "library": imp["lib"], "nid": f"0x{int(imp['nid']):08x}", "name": name,
               "stub_va": f"0x{stub:08x}", "stub_guest": f"0x{LOAD_BASE + stub:08x}",
               "symbol": f"gen_callee_{stub:08x}", **proto}
        regs = assign_registers(row["params"])
        if regs and regs[-1][0] + regs[-1][1] > 8:
            row["stack_params"] = [p["name"] for p, (r, n) in zip(row["params"], regs) if r + n > 8]
        row["c_prototype"] = c_prototype(row)
        rows.append(row)
    unused = sorted(set(protos) - used)
    if unused:
        sys.exit(f"prototypes for names not in the import list: {unused}")
    table = {
        "version": 1,
        "notes": "Generated by tools/native/gen_hle_shims.py table; edit the prototype lists there. "
                 "slot = ELF import-stub scan order (HLE import slot). stub_guest = 0x08804000 + stub_va. "
                 "Types: s32 u32 s64 u64 ptr(void *) cptr(const void *) cstr(const char *) "
                 "fnptr(u32 code address) void. source: sdk | hle | trace-argc (arity only).",
        "load_base": f"0x{LOAD_BASE:08x}",
        "imports": rows,
    }
    Path(args.out).write_text(json.dumps(table, indent=1) + "\n")
    counts = {}
    for r in rows:
        counts[r["source"]] = counts.get(r["source"], 0) + 1
    print(f"wrote {args.out}: {len(rows)} imports {counts}")


def reg_exprs(p):
    n, t = p["name"], p["type"]
    if t in ("s64", "u64"):
        return [f"(u32)(u64){n}", f"(u32)((u64){n} >> 32)"]
    if t in ("ptr", "cptr", "cstr"):
        return [f"gt_u32_from_ptr({n})"]
    if t == "fnptr":
        return [f"gt_native_code_to_guest({n})"]
    return [f"(u32){n}"]


def shim_body(e):
    regs = assign_registers(e["params"])
    words = ["0u"] * 8
    nregs = 0
    dropped = []
    for p, (r, n) in zip(e["params"], regs):
        if r + n > 8:
            dropped.append(p["name"])
            continue
        for i, expr in enumerate(reg_exprs(p)):
            words[r + i] = expr
        nregs = r + n
    lines = []
    for d in dropped:
        lines.append(f"    (void){d}; /* guest-stack argument: not marshalled (HLE stub ignores it) */")
    if e["variadic"]:
        # shortcut: integer/pointer varargs only; three are copied so trace args a1..a3 are filled.
        first = len(e["params"])
        lines.append("    va_list ap;")
        lines.append(f"    va_start(ap, {e['params'][-1]['name']});")
        for i in range(first, 4):
            words[i] = f"(u32)va_arg(ap, u64)"
        nregs = max(nregs, 4)
    if nregs:
        lines.append(f"    const u32 r[{nregs}] = {{{', '.join(words[:nregs])}}};")
        call = f"gt_native_import_call({e['slot']}u, r, {nregs}u)"
    else:
        call = f"gt_native_import_call({e['slot']}u, (const u32 *)0, 0u)"
    if e["variadic"]:
        lines.append("    va_end(ap);")
    ret = e["ret"]
    if ret == "void":
        lines.append(f"    (void){call};")
    elif ret in ("s64", "u64"):
        lines.append(f"    return ({ret}){call};")
    elif ret == "ptr":
        lines.append(f"    return gt_ptr_from_u32((u32){call});")
    elif ret == "u32":
        lines.append(f"    return (u32){call};")
    else:
        lines.append(f"    return ({ret})(u32){call};")
    return lines


def emit_shims(args):
    table = json.loads(Path(args.json).read_text())
    rows = table["imports"]
    head = "/* Generated by tools/native/gen_hle_shims.py from tools/native/imports.json; do not edit. */"
    h = [head, "#ifndef GT_NATIVE_IMPORTS_H", "#define GT_NATIVE_IMPORTS_H", "", '#include "gt_types.h"', "",
         "#ifdef __cplusplus", 'extern "C" {', "#endif", "",
         f"#define GT_NATIVE_IMPORT_COUNT {len(rows)}u", ""]
    for e in rows:
        h.append(f"/* slot {e['slot']}: {e['library']} {e['nid']} {e['name']} ({e['source']}) */")
        h.append(e["c_prototype"] + ";")
    h += ["", "#ifdef __cplusplus", "}", "#endif", "", "#endif", ""]
    c = [head, '#include "gt_native_hle.h"', '#include "gt_native_fn.h"', "",
         "#include <stdarg.h>", "",
         "const GtNativeImport gt_native_imports[] = {"]
    for e in rows:
        code_args = sum(1 << i for i, p in enumerate(e["params"]) if p["type"] == "fnptr")
        c.append(f'    {{{e["nid"]}u, {e["stub_va"]}u, "{e["library"]}", "{e["name"]}", {code_args}u}},')
    c += ["};", f"const uint32_t gt_native_import_count = {len(rows)}u;", "",
          "#ifndef _WIN32 /* there only the game image has the shims (gt_game_image.h) */",
          '#include "gt_native_imports.h"', ""]
    for e in rows:
        c.append(f"/* slot {e['slot']}: {e['library']} {e['nid']} {e['name']} */")
        c.append(e["c_prototype"])
        c.append("{")
        c += shim_body(e)
        c.append("}")
        c.append("")
    c += ["#endif", ""]
    Path(args.out_h).write_text("\n".join(h))
    Path(args.out_c).write_text("\n".join(c))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    t = sub.add_parser("table", help="build tools/native/imports.json")
    t.add_argument("--imports", default=str(ROOT / "tools/trace/imports.json"))
    t.add_argument("--argc", default=str(ROOT / "tools/trace/argc.json"))
    t.add_argument("--out", default=str(ROOT / "tools/native/imports.json"))
    s = sub.add_parser("shims", help="emit gt_native_imports.h and gt_native_shims.c")
    s.add_argument("--json", default=str(ROOT / "tools/native/imports.json"))
    s.add_argument("--out-h", required=True)
    s.add_argument("--out-c", required=True)
    args = ap.parse_args()
    if args.cmd == "table":
        build_table(args)
    else:
        emit_shims(args)


if __name__ == "__main__":
    main()
