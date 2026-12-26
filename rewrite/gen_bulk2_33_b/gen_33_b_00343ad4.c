/* GT PSP EBOOT 0x00343ad4 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00343ad4(u16 *object, u32 value2)
{
  if (0x514 < value2)
  {
    value2 = 0x514;
  }
  *object = (s16) value2;
  return;
}
