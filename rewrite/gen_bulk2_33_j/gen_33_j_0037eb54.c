/* GT PSP EBOOT 0x0037eb54 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037eb54(u32 value, u32 value2, u32 value3)
{
  u32 result;
  s32 offset;
  u32 word;
  result = gen_data_005700e8;
  word = 0x80440005;
  if (value < 8)
  {
    word = 0x8044000a;
    if (value2 < 0x80)
    {
      offset = value * 0x40;
      word = 0x8044000a;
      if ((value3 < 0x80) && ((word = 0x80440006, ((*((s32 *) (((void *) gen_arrs32_0056fcd4) + offset))) != 0) || (((*((u32 *) (((void *) gen_arru32_0056fcec) + offset))) & 0x400) != 0))))
      {
        if (((u32 *) gen_arru8_0056fcf0)[value * 0x10] == 0)
        {
          *((u16 *) (((void *) gen_arru16_0056fd04) + offset)) = 0;
          ((u32 *) gen_arru8_0056fcf0)[value * 0x10] = 1;
          *((u32 *) (((void *) gen_arru32_0056fd00) + offset)) = 0;
          *((u32 *) (((void *) gen_arru32_0056fcf4) + offset)) = 0;
          *((u16 *) (((void *) gen_arru16_0056fd06) + offset)) = 0;
          *((s32 *) (((void *) gen_arrs32_0056fcdc) + offset)) = ((s32) (value2 * 0x1000)) / 0x7f;
          *((s32 *) (((void *) gen_arrs32_0056fce0) + offset)) = ((s32) (value3 * 0x1000)) / 0x7f;
          *((u32 *) (((void *) gen_arru32_0056fcfc) + offset)) = 0;
          gen_callee_004769a0(result, 1);
          word = 0;
        }
        else
        {
          *((u32 *) (((void *) gen_arru32_0056fef0) + offset)) = 1;
          *((u32 *) (((void *) gen_arru32_0056ff00) + offset)) = 0;
          *((u32 *) (((void *) gen_arru32_0056fef4) + offset)) = 0;
          *((u16 *) (gen_arru16_0056ff04 + offset)) = 0;
          *((u16 *) (gen_arru16_0056ff06 + offset)) = 0;
          *((u32 *) (gen_arru32_0056fcec + offset)) = (*((u32 *) (gen_arru32_0056fcec + offset))) | 0x110000;
          *((s32 *) (gen_arrs32_0056fedc + offset)) = ((s32) (value2 * 0x1000)) / 0x7f;
          *((s32 *) (gen_arrs32_0056fee0 + offset)) = ((s32) (value3 * 0x1000)) / 0x7f;
          *((u32 *) (gen_arru32_0056fefc + offset)) = 0;
          word = 0;
        }
      }
    }
  }
  return word;
}
