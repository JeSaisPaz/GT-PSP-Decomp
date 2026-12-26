/* GT PSP EBOOT 0x000745c8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000745c8(void *value, u32 value2)
{
  GenFrame_000745c8 frame;
  void *handle;
  s32 state;
  s32 state2;
  u32 *handle2;
  u64 result;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  void *handle7;
  s32 state3;
  u64 result2;
  u64 result3;
  u64 result4;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_3c);
  state = gen_callee_b9cf80_000715b4(value, handle);
  handle3 = gen_callee_638d9f_002b456c(frame.f_3c);
  result = gen_callee_58fe79_00373bf4(handle3);
  frame.f_2c = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result, (s32) (((u64) result) >> 0x20)));
  handle4 = gen_callee_638d9f_002b456c(frame.f_3c);
  result2 = gen_callee_58fe79_00373bf4(handle4);
  frame.f_28 = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result2, (s32) (((u64) result2) >> 0x20)));
  handle5 = gen_callee_638d9f_002b456c(frame.f_3c);
  result3 = gen_callee_58fe79_00373bf4(handle5);
  frame.f_24 = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result3, (s32) (((u64) result3) >> 0x20)));
  handle6 = gen_callee_638d9f_002b456c(frame.f_3c);
  result4 = gen_callee_58fe79_00373bf4(handle6);
  frame.f_20 = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result4, (s32) (((u64) result4) >> 0x20)));
  handle7 = gen_callee_638d9f_002b456c(frame.f_3c);
  if ((0 < frame.f_34) && ((state2 = gen_callee_d54b6a_000716f0(value, gen_tbl_0049c088, handle7), state2 != 0)))
  {
    state2 = gen_callee_35e578_000669a0(state2, 2);
    handle2 = &frame.f_2c;
    if (state2 != 0)
    {
      if (state == 0)
      {
        handle2 = 0;
      }
      gen_callee_011eb8_0007e4f8(state2, handle2);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((state3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff), state3 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
