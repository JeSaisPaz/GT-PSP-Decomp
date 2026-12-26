/* GT PSP EBOOT 0x00325d9c - leaf helper */
#include "gen_bulk2_2c_p.h"

u64 gen_2c_p_00325d9c(u8 *object, s32 value2)
{
  s32 offset;
  u32 word;
  u32 word2;
  u8 *handle;
  word = 0;
  word2 = 0;
  if (value2 != 0)
  {
    handle = ((u8 *) object) + value2;
    do
    {
      offset = (((*object) ^ word) & 0xff) * 8;
      object = object + 1;
      word = gen_arru32_004d5688[offset >> 2] ^ ((word2 << 0x18) | (word >> 8));
      word2 = gen_arru32_004d568c[offset >> 2] ^ (word2 >> 8);
    }
    while (handle != object);
  }
  return (((u64) word2) << 32) | ((u32) word);
}
