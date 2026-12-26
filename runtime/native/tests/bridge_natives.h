/* Guest code of native_bridge_tests: the native half (bridge_natives.c); the recompiled half is in
 * bridge_tests.cpp. Addresses are test-only, not EBOOT code. */
#ifndef GT_NATIVE_BRIDGE_NATIVES_H
#define GT_NATIVE_BRIDGE_NATIVES_H

#include "gt_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Chosen to run recompiled: the native bodies only report that they ran. */
#define BT_MIX10 0x08B00000u
#define BT_FMIX 0x08B00010u
#define BT_ADD64 0x08B00020u
#define BT_OUT 0x08B00030u
#define BT_APPLY 0x08B00040u
#define BT_SLEEP 0x08B00050u
#define BT_SPIN 0x08B00060u
#define BT_NEST 0x08B00070u
#define BT_DRIVER 0x08B00080u
s32 bt_mix10(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
float bt_fmix(s32 a, float x, float y, s32 b);
u64 bt_add64(u32 a, u64 b, u64 c);
void bt_out(u32 *p, s16 h, u8 b);
s32 bt_apply(s32 (*fn)(s32), s32 v);
s32 bt_sleep(u32 us);
s32 bt_spin(volatile u32 *flag);
s32 bt_nest(s32 depth);
u32 bt_driver(void);

/* Native, called by recompiled code. */
#define BN_MIX10 0x08B00100u
#define BN_FMIX 0x08B00110u
#define BN_ADD64 0x08B00120u
#define BN_OUT 0x08B00130u
#define BN_TRIPLE 0x08B00140u
#define BN_NEST 0x08B00150u
#define BN_START 0x08B00160u
#define BN_THREAD 0x08B00170u
#define BN_ALARM 0x08B00180u
s32 bn_mix10(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
float bn_fmix(s32 a, float x, float y, s32 b);
u64 bn_add64(u32 a, u64 b, u64 c);
void bn_out(u32 *p, s16 h, u8 b);
s32 bn_triple(s32 v);
s32 bn_nest(s32 depth);
u32 bn_module_start(u32 arglen, void *argp);
u32 bn_thread(u32 arglen, void *argp);
u32 bn_alarm(void *common);

struct BridgeTestLog {
    u32 native_body_runs; /* a chosen function ran its native body */
    s32 mix;
    float fmix;
    u64 add64;
    u32 out[2];
    s32 apply_native_ptr; /* function pointer = native address */
    s32 apply_guest_ptr;  /* function pointer = guest address, as recompiled code stores it */
    s32 call_guest_addr;  /* native call through a guest code address */
    s32 nest;
    u32 driver;
    s32 sleep;
    u32 other_thread_ticks; /* bn_thread's progress while bt_sleep blocked */
    s32 spin;
    u32 done;
};
extern struct BridgeTestLog bridge_test_log;

#ifdef __cplusplus
}
#endif

#endif
