/* GT PSP EBOOT 0x00072c7c - leaf helper */
#include "gen_front_06.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00072c7c(u32 *object, u32 value2)
{
  GenFrame_00072c7c frame;
  void *handle;
  s32 state;
  float fvalue;
  u64 result;
  u64 result2;
  void *handle2;
  u32 result3;
  gen_callee_8f6f21_002b45f0(frame.f_4c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_4c);
  result = gen_callee_58fe79_00373bf4(handle);
  handle2 = gen_callee_638d9f_002b456c(frame.f_4c);
  result2 = gen_callee_58fe79_00373bf4(handle2);
  result3 = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result, (s32) (((u64) result) >> 0x20)));
  fvalue = (float) gen_callee_67da7e_0036dec8((s32) result2, (s32) (((u64) result2) >> 0x20));
  gen_callee_d1eb6d_00067130(gt_fpu_from_bits(result3), (GenMulF(fvalue, 60.0f)), gt_fpu_from_bits(0), *object);
  if (((GT_LOAD_P(u8, frame.f_4c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_4c[0]) + (-0xc), frame.f_50);
  }
  return;
}
