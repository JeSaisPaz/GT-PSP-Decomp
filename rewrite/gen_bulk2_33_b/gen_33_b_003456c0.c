/* GT PSP EBOOT 0x003456c0 - leaf helper */
#include "gen_bulk2_33_b.h"

u8 *gen_33_b_003456c0(u32 value, s32 value2)
{
  if ((0xd < value) || (1 < (value - 1)))
  {
    return gen_arru8_004915b4;
  }
  if ((GenSrem(value2, 100) - 10U) < 10)
  {
    return gen_arru8_004b1758;
  }
  value2 = GenSrem(value2, 10);
  if (value2 == 1)
  {
    return gen_arru8_004b175c;
  }
  if (value2 == 2)
  {
    return gen_arru8_004b1760;
  }
  if (value2 == 3)
  {
    return gen_arru8_004b1764;
  }
  return gen_arru8_004b1758;
}
