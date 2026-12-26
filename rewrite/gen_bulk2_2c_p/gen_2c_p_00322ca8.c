/* GT PSP EBOOT 0x00322ca8 - leaf helper */
#include "gen_bulk2_2c_p.h"

typedef struct GenView_00322ca8 {
  u8 pad_0[6];
  s16 f_6;
  u8 pad_8[8];
} GenView_00322ca8;
_Static_assert(sizeof(GenView_00322ca8) == 0x10, "GenView_00322ca8 size");

void gen_2c_p_00322ca8(GenObj_2c_p_arg0_705642 *value, s32 value2)
{
  s32 offset;
  GenView_00322ca8 *cursor = (void *) value;
  value2 = value2 + (-1);
  if (0 < value2)
  {
    offset = 0;
    do
    {
      gen_callee_00322c84(cursor, offset);
      offset = offset + 1;
      cursor->f_6 = (s16) offset;
      cursor = cursor + 1;
    }
    while (value2 != offset);
  }
  gen_callee_00322c84(cursor, value2);
  return;
}
