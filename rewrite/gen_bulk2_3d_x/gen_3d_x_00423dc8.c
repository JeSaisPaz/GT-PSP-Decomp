/* GT PSP EBOOT 0x00423dc8 - leaf helper */
#include "gen_bulk2_3d_x.h"

void gen_3d_x_00423dc8(s32 value, s32 value2, s32 value3)
{
  if (value3 != value2)
  {
    do
    {
      gen_callee_003fabac(value, value + 4, value2 + 0x10);
      value2 = gen_callee_0035b16c(value2);
    }
    while (value3 != value2);
  }
  return;
}
