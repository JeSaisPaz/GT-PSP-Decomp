/* GT PSP EBOOT 0x002db794 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002db794(float fvalue, u32 *object2, s32 value3, u32 value4)
{
  if (0 < value3)
  {
    do
    {
      value3 = value3 + (-1);
      gen_callee_002db670(fvalue, *object2, value4);
      object2 = object2 + 1;
    }
    while (value3 != 0);
  }
  return;
}
