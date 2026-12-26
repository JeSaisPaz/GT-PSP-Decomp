/* GT PSP EBOOT 0x0037e0e0 - leaf helper */
#include "gen_bulk2_33_j.h"

u64 gen_33_j_0037e0e0(GenObj_33_j_arg0_339e38 *value, GenObj_33_j_arg0_339e38 *value2)
{
  GenFrame_0037e0e0 frame;
  s32 state;
  s32 offset;
  s32 offset2;
  u64 result;
  u64 result2;
  result = gen_callee_0037dd9c(value, &frame.f_30);
  offset = (s32) (((u64) result) >> 0x20);
  result2 = gen_callee_0037dd9c(value2, frame.f_2c);
  offset2 = (s32) (((u64) result2) >> 0x20);
  state = (frame.f_30 - frame.f_2c[0]) + ((value->f_10 - value2->f_10) * 0x20);
  if (state < 1)
  {
    return gen_callee_0036d720((s32) result, offset, (s32) result2, offset2 + (state * (-0x100000)));
  }
  return gen_callee_0036d720((s32) result, (state * 0x100000) + offset, (s32) result2, offset2);
}
