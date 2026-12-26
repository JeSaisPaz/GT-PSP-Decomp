/* GT PSP EBOOT 0x002094d4 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002094d4(Arg0Object_bf9f66 *value, s32 value2)
{
  if (value->s16_11a != value2)
  {
    value->s16_11a = (s16) value2;
    value->u32_e4 = value->u32_e4 | 8;
  }
  return;
}
