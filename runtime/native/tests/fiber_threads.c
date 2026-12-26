/* Native guest code for native_fiber_tests: module_start creates a semaphore and two threads of
 * equal priority through the HLE shims; the threads interleave on sceKernelDelayThread, thread A
 * then blocks in sceKernelWaitSema until thread B signals, and B's alarm handler (run by the HLE
 * synchronously, on the idle0 identity) makes an import of its own. Names and argument blocks are
 * locals: fiber stacks are guest memory, so the HLE reads them directly. */
#include "fiber_threads.h"
#include "gt_native_imports.h"

#include <stdint.h>
#include <string.h>

struct FiberTestLog fiber_test_log;
static s32 g_sema;
static s32 g_alarm;

static void note(u32 code, const void *local)
{
    struct FiberTestLog *l = &fiber_test_log;
    if (l->count >= FIBER_LOG_MAX)
        return;
    l->code[l->count] = code;
    l->thread[l->count] = gen_callee_004769e8(); /* sceKernelGetThreadId */
    l->local[l->count] = (u32)(uintptr_t)local;
    ++l->count;
}

u32 fiber_test_thread_a(u32 arglen, void *argp)
{
    char marker = 'a';
    note(0x0A00u | (arglen == 4u ? *(const u32 *)argp : 0xFFu), &marker);
    for (u32 i = 0; i < 3u; ++i) {
        note(0xA0u + i, &marker);
        gen_callee_00476988(1000u); /* sceKernelDelayThread */
    }
    note(0xAAu, &marker);
    gen_callee_00476a20(g_sema, 1, (void *)0); /* sceKernelWaitSema: blocks until B signals */
    note(0xABu, &marker);
    return 0u;
}

u32 fiber_test_thread_b(u32 arglen, void *argp)
{
    char marker = 'b';
    note(0x0B00u | (arglen == 4u ? *(const u32 *)argp : 0xFFu), &marker);
    g_alarm = gen_callee_00476a48(1500u, FIBER_TEST_GUEST_ALARM, (void *)0); /* sceKernelSetAlarm */
    for (u32 i = 0; i < 3u; ++i) {
        note(0xB0u + i, &marker);
        gen_callee_00476988(1000u);
    }
    note(0xBAu, &marker);
    gen_callee_00476a60(g_alarm);  /* sceKernelCancelAlarm */
    gen_callee_00476a08(g_sema, 1); /* sceKernelSignalSema: A becomes ready, equal priority keeps B running */
    note(0xBBu, &marker);
    return 7u;
}

u32 fiber_test_alarm_handler(void *common)
{
    char marker = 'c';
    (void)common;
    note(0xC0u, &marker); /* note() imports sceKernelGetThreadId: an import inside a synchronous call */
    return 0u;
}

u32 fiber_test_module_start(u32 arglen, void *argp)
{
    char name[16];
    u32 tag;
    (void)arglen;
    (void)argp;
    strcpy(name, "fiber_sema");
    g_sema = gen_callee_00476998(name, 0u, 0, 1, (void *)0); /* sceKernelCreateSema(init 0, max 1) */
    strcpy(name, "thread_a");
    const s32 a = gen_callee_00476a18(name, FIBER_TEST_GUEST_A, 0x20, 0x4000, 0u, (void *)0);
    strcpy(name, "thread_b");
    /* A native function address as entry: the shim turns it into the guest VA for the HLE. */
    const s32 b = gen_callee_00476a18(name, (u32)(uintptr_t)&fiber_test_thread_b, 0x20, 0x4000, 0u, (void *)0);
    tag = 1u;
    gen_callee_004769d0(a, 4u, &tag); /* sceKernelStartThread: the HLE copies tag onto A's guest stack */
    tag = 2u;
    gen_callee_004769d0(b, 4u, &tag);
    note(0x50u, name);
    return 0u;
}
