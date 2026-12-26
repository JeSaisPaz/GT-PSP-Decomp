/* GT PSP EBOOT 0x003bb9b8 - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg2_0d1c38 *gen_38_e_003bb9b8(GenObj_38_e_arg0_b8c34f *value, void *value2, GenObj_38_e_arg2_0d1c38 *value3)
{
  GenFrame_003bb9b8 frame;
  s32 offset;
  s32 offset2;
  s32 offset3;
  u32 result;
  u32 result2;
  s32 offset4;
  while (value2 != value)
  {
    if (value3 != 0)
    {
      offset4 = 0;
      gen_callee_0039032c(value3, value);
      offset2 = value->f_4;
      offset = value->f_8;
      value3->f_4_u32 = 0;
      offset3 = 0;
      offset = (offset - offset2) >> 4;
      value3->f_8_u32 = 0;
      value3->f_c_u32 = 0;
      if (offset != 0)
      {
        offset4 = offset << 4;
        offset3 = gen_callee3_00331da0(offset4);
      }
      value3->f_8 = offset3;
      value3->f_4 = offset3;
      result2 = value->f_8_u32;
      result = value->f_4_u32;
      value3->f_c = offset3 + offset4;
      result = gen_callee2_003bac68(result, result2, offset3, frame.f_30);
      value3->f_8_u32 = result;
      value3->f_10 = value->f_10;
    }
    value3 = ((void *) value3) + 0x14;
    value = ((void *) value) + 0x14;
  }

  return value3;
}
