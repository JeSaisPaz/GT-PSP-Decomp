/* GT PSP EBOOT 0x00325e00 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00325e00(u32 value, u8 *object2, s32 value3)
{
  u8 word;
  u8 *handle;
  handle = ((u8 *) object2) + value3;
  if (value3 != 0)
  {
    do
    {
      word = *object2;
      object2 = object2 + 1;
      value = gen_arru32_004d5e88[((u32) word) ^ (value >> 0x18)] ^ (value << 8);
    }
    while (handle != object2);
  }
  return value;
}
