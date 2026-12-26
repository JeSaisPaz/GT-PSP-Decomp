/* Native guest code for native_bridge_tests; see bridge_natives.h. */
#include "bridge_natives.h"
#include "gt_native_imports.h"

#include <string.h>

struct BridgeTestLog bridge_test_log;
static volatile u32 g_ticks;

s32 bn_mix10(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j)
{ return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j; }
float bn_fmix(s32 a, float x, float y, s32 b) { return (float)a + 2.0f * x + 4.0f * y + 8.0f * (float)b; }
u64 bn_add64(u32 a, u64 b, u64 c) { return a + b + 2u * c; }
void bn_out(u32 *p, s16 h, u8 b)
{
    p[0] = (u32)(s32)h;
    p[1] = b;
}
s32 bn_triple(s32 v) { return 3 * v; }
s32 bn_nest(s32 depth) { return depth == 0 ? 0 : 1 + bt_nest(depth - 1); }

u32 bn_alarm(void *common)
{
    *(volatile u32 *)common = 1u;
    return 0u;
}

u32 bn_thread(u32 arglen, void *argp)
{
    (void)arglen;
    (void)argp;
    for (u32 i = 0; i < 4u; ++i) {
        ++g_ticks;
        gen_callee_00476988(100u); /* sceKernelDelayThread */
    }
    return 0u;
}

u32 bn_module_start(u32 arglen, void *argp)
{
    struct BridgeTestLog *l = &bridge_test_log;
    char name[16];
    volatile u32 flag = 0u;
    (void)arglen;
    (void)argp;
    l->mix = bt_mix10(1, 2, 3, 4, 5, 6, 7, 8, 9, -10);
    l->fmix = bt_fmix(1, 0.5f, 0.25f, 3);
    l->add64 = bt_add64(1u, 0x100000002ull, 0x7000000030ull);
    bt_out(l->out, (s16)-5, (u8)200u);
    l->apply_native_ptr = bt_apply(&bn_triple, 14);
    l->apply_guest_ptr = bt_apply((s32 (*)(s32))gt_ptr_from_u32(BN_TRIPLE), 15);
    l->call_guest_addr = ((s32 (*)(s32))gt_ptr_from_u32(BN_TRIPLE))(5) +
                         ((s32 (*)(s32))gt_ptr_from_u32(BT_NEST))(0);
    l->nest = bt_nest(6);
    l->driver = bt_driver();
    strcpy(name, "ticker");
    const s32 t = gen_callee_00476a18(name, BN_THREAD, 0x20, 0x4000, 0u, (void *)0); /* sceKernelCreateThread */
    gen_callee_004769d0(t, 0u, (void *)0); /* sceKernelStartThread */
    l->sleep = bt_sleep(1000u);
    l->other_thread_ticks = g_ticks;
    gen_callee_00476a48(5000u, (u32)(uintptr_t)&bn_alarm, (void *)&flag); /* sceKernelSetAlarm */
    l->spin = bt_spin(&flag);
    l->done = 1u;
    return 0u;
}
