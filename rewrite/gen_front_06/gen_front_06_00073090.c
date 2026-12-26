/* GT PSP EBOOT 0x00073090 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00073090(u32 value, u32 value2)
{
  GenFrame_00073090 frame;
  void *handle;
  s32 state;
  u64 result;
  float fvalue;
  s32 state2;
  gen_callee_8f6f21_002b45f0(frame.f_44, value2);
  gen_callee_038dcc_000715e4(value, frame.f_5c, frame.f_44, 3);
  gen_callee_038dcc_000715e4(value, &frame.f_50, frame.f_44, 3);
  handle = gen_callee_638d9f_002b456c(frame.f_44);
  result = gen_callee_58fe79_00373bf4(handle);
  fvalue = GenBitsF32((u32) gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result, (s32) (((u64) result) >> 0x20))));
  if ((6 < frame.f_3c) && ((state = gen_callee_e5526b_000717b0(value, gen_str_0049c074), state != 0)))
  {
    frame.f_50 = GenMulF(frame.f_50, 0.017453292f);
    frame.f_4c = GenMulF(frame.f_4c, 0.017453292f);
    frame.f_48 = GenMulF(frame.f_48, 0.017453292f);
    gen_callee_b57d44_0006e6b8(fvalue, state, frame.f_5c, &frame.f_50);
  }
  if (((GT_LOAD_P(u8, frame.f_44[0]) + (-0xc)) != gen_arru8_00571298) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_44[0]) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_44[0]) + (-0xc), frame.f_60);
  }
  return;
}
