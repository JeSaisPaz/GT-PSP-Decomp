/* GT PSP EBOOT 0x00209024 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00209024(Arg0Object_793ad2 *value, s32 value2)
{
  if (value->s16_11e != value2)
  {
    value->s16_11e = (s16) value2;
    value->u32_e4 = value->u32_e4 | 8;
  }
  return;
}
