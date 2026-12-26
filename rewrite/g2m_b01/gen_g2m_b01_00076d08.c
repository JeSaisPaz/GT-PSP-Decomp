/* GT PSP EBOOT 0x00076d08 - leaf helper */
#include "g2m_b01.h"
s32 gen_g2m_b01_00076d08(Arg0Object_5f5451 *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  return FUN_00076cdc(value->u32_4, value2, value3);
}
