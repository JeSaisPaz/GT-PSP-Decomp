/* GT PSP EBOOT 0x003720a8 - leaf helper */
#include "gen_bulk2_33_i.h"

u32 gen_33_i_003720a8(GenObj_33_i_arg0_9d3597 *value, s32 value2, s32 value3)
{
  GenFrame_003720a8 frame;
  u32 result;
  result = gen_callee_00371edc((value->f_10 & 0x7ff) >> 3, value);
  gen_callee2_00371da0((value->f_10 & 0x7ff) >> 3, result, value2 + 8, &frame.f_30);
  gen_callee2_00371da0((value->f_10 & 0x7ff) >> 3, result, value3 + 8, frame.f_2c);
  result = 1;
  if ((frame.f_30 <= frame.f_2c[0]) && ((result = 0xffffffff, frame.f_2c[0] <= frame.f_30)))
  {
    result = 0;
  }
  return result;
}
