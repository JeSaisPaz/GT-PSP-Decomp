/* GT PSP EBOOT 0x00313744 - leaf helper */
#include "gen_bulk2_2c_l.h"

s32 gen_2c_l_00313744(GenObj_2c_l_arg0_8cbe97 *value, GenObj_2c_l_arg1_7b8a10 *value2, GenObj_2c_l_arg2_31e67e *object3)
{
  s32 offset;
  s32 offset2;
  offset = 0;
  if (value2->f_15 == '\0')
  {
    if (value->f_19dd == '\0')
    {
      GT_STORE_P(value->f_19e0 , value2);
      value->f_19f8_u32 = 0;
      value->f_19fc = 0;
      offset2 = object3->f_0;
      offset = object3->f_4;
      value->f_19dd_u8 = 1;
      value->f_1c = offset2 + offset;
      value->f_14 = offset2;
      value->f_18 = offset2;
      gen_callee_00324c74(((void *) value) + 0x18d4);
    }
    else
    {
      offset = object3->f_0;
      value->f_19f0 = object3->f_4;
      value->f_19ec = offset;
      gen_callee_00324c74(((void *) value) + 0x1984);
    }
    gen_callee_00324c44(((void *) value) + 0x19b0);
    offset = value->f_19f8;
    if (offset == 0)
    {
      offset = value->f_19f4;
    }
  }
  return offset;
}
