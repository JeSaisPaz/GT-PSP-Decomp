/* GT PSP EBOOT 0x0034e870 - leaf helper */
#include "gen_bulk2_33_c.h"

u32 gen_33_c_0034e870(GenObj_33_c_arg0_2a8d8e *object, s32 value2, s32 value3, s32 value4)
{
  s32 state;
  state = 4;
  if (value4 != 3)
  {
    state = 2;
  }
  state = gen_callee2_00355ac8((state * ((value2 + 0x3fU) & 0xffffffc0)) * value3);
  object->f_0 = state;
  if (state != 0)
  {
    object->f_1c = value3;
    object->f_4 = value4;
    object->f_18 = value2;
    object->f_8 = value2;
    object->f_c = value3;
    object->f_10 = 0;
    object->f_14 = 0;
  }
  return (u8) (state != 0);
}
