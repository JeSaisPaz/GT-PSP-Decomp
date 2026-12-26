/* GT PSP EBOOT 0x00323488 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00323488(GenObj_2c_p_arg0_9daef1 *value)
{
  u16 offset;
  u32 offset2;
  s32 result;
  u32 offset3;
  offset2 = (u32) value->f_3e_u16;
  do
  {
    offset2 = offset2 & 0xffff;
    if (offset2 == 1)
    {
      label_1:
      gen_callee_00323474(value, value->f_3c);

      gen_callee_00323444(value, value->f_3c);
      label_2:
      value->f_3e_u16 = 0;

      return;
    }
    if (offset2 == 0)
      goto label_2;
    if (offset2 == 2)
    {
      gen_callee2_00323474(value, value->f_3c);
      gen_callee_00323444(value, value->f_3c);
      goto label_1;
    }
    if (offset2 < 0xb)
    {
      gen_callee2_00323474(value, 0x11);
      gen_callee_00323444(value, 0x11);
      gen_callee2_00323474(value, offset2 - 3);
      offset = value->f_3e_u16;
      offset3 = offset2;
    }
    else
    {
      gen_callee2_00323474(value, 0x12);
      gen_callee_00323444(value, 0x12);
      result = 0x7f;
      offset3 = 0x8a;
      if (offset2 < 0x8b)
      {
        result = offset2 - 0xb;
        offset3 = offset2;
      }
      gen_callee2_00323474(value, result);
      offset = value->f_3e_u16;
    }
    offset2 = offset - offset3;
    value->f_3e = (s16) offset2;
  }
  while (1);
}
