// Fatal-signal report of gt_native (note 65, G3 bring-up).
//
// SIGSEGV, SIGBUS, SIGILL, SIGFPE and SIGABRT print, on stderr and in the run log: the signal, the
// fault address, rip/rsp/rbp, the running guest thread and virtual time, then the backtrace with
// the guest function of each frame (nearest guest->native table entry at or below the address) and,
// when addr2line is on PATH, its symbolized form (function, file:line; the rewrite is built -g1).
// The HLE trace and the log are flushed, then the signal's default action ends the process
// (rc 128 + signal, as without the handler).
#pragma once

namespace gt::native {

// Call first thing in main, after the arena reservation.
void install_crash_report();

// Indexes the guest->native table for the report; call after gt_native_fn_register.
void index_crash_report_functions();

} // namespace gt::native
