/* Native guest code for native_fiber_tests (fiber_threads.c). */
#ifndef GT_NATIVE_FIBER_THREADS_H
#define GT_NATIVE_FIBER_THREADS_H

#include "gt_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Guest entry addresses the test registers in the guest->native table (not real EBOOT code). */
#define FIBER_TEST_GUEST_START 0x08A00000u
#define FIBER_TEST_GUEST_A 0x08A00010u
#define FIBER_TEST_GUEST_B 0x08A00020u
#define FIBER_TEST_GUEST_ALARM 0x08A00030u

#define FIBER_LOG_MAX 64u
struct FiberTestLog {
    u32 count;
    u32 code[FIBER_LOG_MAX];
    s32 thread[FIBER_LOG_MAX]; /* sceKernelGetThreadId() when the event was noted */
    u32 local[FIBER_LOG_MAX];  /* address of a local of the noting function */
};
extern struct FiberTestLog fiber_test_log;

u32 fiber_test_module_start(u32 arglen, void *argp);
u32 fiber_test_thread_a(u32 arglen, void *argp);
u32 fiber_test_thread_b(u32 arglen, void *argp);
u32 fiber_test_alarm_handler(void *common);

#ifdef __cplusplus
}
#endif

#endif
