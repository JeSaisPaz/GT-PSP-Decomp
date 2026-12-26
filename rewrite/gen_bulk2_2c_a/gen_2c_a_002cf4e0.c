/* GT PSP EBOOT 0x002cf4e0 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cf4e0(GenObj_2c_a_arg0_f56df3 *object)
{
  void *cursor;
  s32 offset;
  s32 offset2;
  if (0 < object->f_4)
  {
    offset2 = 0;
    cursor = GT_LOAD_P(void, object->f_0);
    while (1)
    {
      offset = offset2 * 0x20;
      offset2 = offset2 + 1;
      gen_callee_002b53b4(cursor + offset);
      *((u8 *) ((GT_LOAD_P(void, object->f_0) + offset) + 0x10)) = 0;
      if (object->f_4 <= offset2)
        break;
      cursor = GT_LOAD_P(void, object->f_0);
    }

  }
  return;
}
