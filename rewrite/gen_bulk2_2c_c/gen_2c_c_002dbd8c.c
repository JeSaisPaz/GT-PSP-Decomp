/* GT PSP EBOOT 0x002dbd8c - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002dbd8c(u32 *object, s32 value2, u32 value3)
{
  if (0 < value2)
  {
    do
    {
      value2 = value2 + (-1);
      gen_callee_002dbcec(*object, value3);
      object = object + 1;
    }
    while (value2 != 0);
  }
  return;
}
