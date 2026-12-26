/* Native bodies of the functions native_bridge_tests runs recompiled: they must never run. In their own
 * file so their callers cannot inline them. */
#include "bridge_natives.h"

#define NATIVE_BODY(ret) (++bridge_test_log.native_body_runs, (ret))
s32 bt_mix10(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j)
{ return NATIVE_BODY(a + b + c + d + e + f + g + h + i + j); }
float bt_fmix(s32 a, float x, float y, s32 b) { return NATIVE_BODY((float)a + x + y + (float)b); }
u64 bt_add64(u32 a, u64 b, u64 c) { return NATIVE_BODY(a ^ b ^ c); }
void bt_out(u32 *p, s16 h, u8 b) { p[0] = NATIVE_BODY((u32)(h + b)); }
s32 bt_apply(s32 (*fn)(s32), s32 v) { return NATIVE_BODY(fn != 0 ? v : 0); }
s32 bt_sleep(u32 us) { return NATIVE_BODY((s32)us); }
s32 bt_spin(volatile u32 *flag) { return NATIVE_BODY((s32)*flag); }
s32 bt_nest(s32 depth) { return NATIVE_BODY(depth); }
u32 bt_driver(void) { return NATIVE_BODY(0u); }
