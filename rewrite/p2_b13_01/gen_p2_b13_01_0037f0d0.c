/* GT PSP EBOOT 0x0037f0d0 - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_0037f0d0(u32 value)
{
  u8 *gen_arru32_0056fcec_bytes = (u8 *) gen_arru32_0056fcec;
  u32 word;
  s32 offset;
  u32 data_word;
  offset = value * 0x40;
  word = 0x80440005;
  data_word = word;  /* original 0x37f0dc/0x37f0e8 initial return value, cleared at 0x37f104; returned 0x37f120 */
  if ((value < 8) && ((data_word = 0, ((u32 *) gen_arru8_0056fcf0)[value * 0x10] != 0)))
  {
    *((u32 *) (((u8 *) gen_arru32_0056fef0) + offset)) = 0;
    *((u32 *) (gen_arru32_0056fcec_bytes + offset)) = (*((u32 *) (gen_arru32_0056fcec_bytes + offset))) | 0x140000;
  }
  return data_word;
}
