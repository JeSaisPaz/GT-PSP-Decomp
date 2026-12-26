/* GT PSP EBOOT 0x002094b0 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002094b0(Arg0Object_214161 *value, s32 value2)
{
  if (value->s16_118 != value2)
  {
    value->s16_118 = (s16) value2;
    value->u32_e4 = value->u32_e4 | 8;
  }
  return;
}
