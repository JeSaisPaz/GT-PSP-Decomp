/* GT PSP EBOOT 0x00326594 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00326594(void *value, u32 value2, void *value3, s32 value4, u32 value5)
{
  u8 word;
  u8 *value_bytes = (u8 *) value;
  word = (value4 + 8U) <= value2;
  if (word)
  {
    gen_callee_00375a88((void *)(value_bytes + 8), value3, value4);
    gen_callee_00326438(GenFloatFromBits(0x3ea770caU), GenFloatFromBits(0x3f5bc524U), value, value4, value5, 0);
  }
  return (u8) (word);
}
