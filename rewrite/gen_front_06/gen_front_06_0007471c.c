/* GT PSP EBOOT 0x0007471c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007471c(void *value, u32 value2)
{
  GenFrame_0007471c frame;
  void *handle;
  s32 state;
  u32 result;
  u64 result2;
  void *handle2;
  s32 state2;
  s32 state3;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_3c);
  result2 = gen_callee_58fe79_00373bf4(handle);
  result = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result2, (s32) (((u64) result2) >> 0x20)));
  handle2 = gen_callee_638d9f_002b456c(frame.f_3c);
  if (((0 < frame.f_34) && ((state = gen_callee_d54b6a_000716f0(value, gen_tbl_0049c088, handle2), state != 0))) && ((state2 = gen_callee_35e578_000669a0(state, 2), state2 != 0)))
  {
    gen_callee_6c368a_0007da5c(gt_fpu_from_bits(result), state2);
  }
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((state3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff), state3 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
