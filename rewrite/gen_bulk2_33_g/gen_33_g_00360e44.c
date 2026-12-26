/* GT PSP EBOOT 0x00360e44 - leaf helper */
#include "gen_bulk2_33_g.h"

s32 gen_33_g_00360e44(GenObj_33_g_arg0_3bbd2b *value, u8 value2)
{
  if (((*((u8 *) (((void *) GT_LOAD_P(void, value->f_18)) + ((u32) value2)))) & 1) != 0)
  {
    value2 = value2 + 0x20;
  }
  return (s32) ((s8) value2);
}
