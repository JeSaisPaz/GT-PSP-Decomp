/* GT PSP EBOOT 0x00344944 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00344944(GenObj_33_b_arg0_20387f *object, s32 value2)
{
  s32 offset;
  s32 offset2;
  if (object->f_0 != 0)
  {
    object->f_0 = value2 + object->f_0;
  }
  if (object->f_8 != 0)
  {
    object->f_8 = value2 + object->f_8;
  }
  if (0 < object->f_4)
  {
    offset2 = 0;
    offset = object->f_8;
    while (1)
    {
      gen_callee_0034491c(offset + (offset2 * 8), value2);
      offset2 = offset2 + 1;
      if (object->f_4 <= offset2)
        break;
      offset = object->f_8;
    }

  }
  return;
}
