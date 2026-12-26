/* GT PSP EBOOT 0x00248fec - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00248fec(float line_height, R4uObj_00248fec_value2 *object, void *object2, u32 value3, u8 value4, u8 value5)
{
  u8 state;
  float fvalue;
  float fvalue2;
  fvalue2 = object->f_30;
  object->f_28_u32 = 0;
  if (fvalue2 <= 0.0f)
  {
    r4u_callee_00248fcc(object, object2, value3, value4, 1);
    fvalue2 = object->f_28;
  }
  else
  {
    object->f_30_u32 = 0;
  }
  state = object->f_58 & 3;
  fvalue = object->f_50 - object->f_48;
  object->f_34 = fvalue2;
  if (state == 1)
  {
    object->f_28 = (fvalue - fvalue2) * 0.5f;
  }
  else
    if (state == 2)
  {
    object->f_28 = fvalue - fvalue2;
  }
  if (value5 == 0)
  {
    r4u_callee_00248fcc(object, object2, value3, value4, 0);
  }
  return (u8) (r4u_callee_00248f24(line_height, object));
}
