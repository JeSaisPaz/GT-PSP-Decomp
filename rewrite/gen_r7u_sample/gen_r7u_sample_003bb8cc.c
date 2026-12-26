/* GT PSP EBOOT 0x003bb8cc - leaf helper */
#include "gen_r7u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r7u_sample_003bb8cc(GenObj_r7u_sample_arg0_0d1c38 *value, s32 value2, GenObj_r7u_sample_arg2_b8c34f *value3)
{
  GenFrame_003bb8cc frame;
  s32 offset;
  s32 offset2;
  s32 offset3;
  u32 result;
  u32 result2;
  s32 offset4;
  s32 offset5;
  if (value2 != 0)
  {
    offset5 = 0;
    do
    {
      offset5 = offset5 + 1;
      if (value != 0)
      {
        offset4 = 0;
        gen_callee_0039032c(value, value3);
        offset = value3->f_8;
        offset2 = value3->f_4;
        value->f_8_u32 = 0;
        offset3 = 0;
        offset = (offset - offset2) >> 4;
        value->f_4_u32 = 0;
        value->f_c_u32 = 0;
        if (offset != 0)
        {
          offset4 = offset << 4;
          offset3 = gen_callee2_00331da0(offset4);
        }
        value->f_8 = offset3;
        value->f_4 = offset3;
        result = value3->f_4_u32;
        result2 = value3->f_8_u32;
        value->f_c = offset3 + offset4;
        result = gen_callee_003bac68(result, result2, offset3, frame.f_30);
        value->f_8_u32 = result;
        value->f_10 = value3->f_10;
      }
      value = ((void *) value) + 0x14;
    }
    while (offset5 != value2);
  }
  return;
}
