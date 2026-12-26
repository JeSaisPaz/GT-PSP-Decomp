/* GT PSP EBOOT 0x003449d0 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_003449d0(GenObj_33_b_arg0_1014b4 *object, s32 value2)
{
  s32 *cursor;
  s32 offset;
  if (object->f_0 == 0x33305452)
  {
    value2 = value2 - object->f_4;
    object->f_4 = value2;
    if ((value2 != 0) && ((offset = 0, cursor = (void *) object, 0 < object->f_c)))
    {
      do
      {
        gen_callee_00344944(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) cursor)))))))))))) + 16, value2);
        offset = offset + 1;
        cursor = cursor + 4;
      }
      while (offset < object->f_c);
    }
  }
  return;
}
