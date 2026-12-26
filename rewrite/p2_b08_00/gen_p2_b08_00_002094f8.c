/* GT PSP EBOOT 0x002094f8 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002094f8(Arg0Object_df6211 *value, s32 value2)
{
  if (value->s16_11c != value2)
  {
    value->s16_11c = (s16) value2;
    value->u32_e4 = value->u32_e4 | 8;
  }
  return;
}
