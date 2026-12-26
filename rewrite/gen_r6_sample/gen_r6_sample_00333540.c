/* GT PSP EBOOT 0x00333540 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 gen_r6_sample_00333540(GenObj_r6_sample_arg0_8aadd1 *value, void *value2, s32 value3)
{
  s32 offset;
  offset = value->f_24;
  if (value3 < offset)
  {
    gen_callee2_00375a88(GT_LOAD_P(void, value->f_20_ptr), value2, value3);
    value->f_24 = value->f_24 - value3;
    value->f_20 = value->f_20 + value3;
  }
  else
  {
    value3 = -1;
    if (offset != 0)
    {
      gen_callee3_00375a88(GT_LOAD_P(void, value->f_20_ptr), value2, offset);
      offset = value->f_24;
      value->f_24_u32 = 0;
      value->f_20 = value->f_20 + offset;
    }
  }
  return value3;
}
