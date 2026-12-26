/* GT PSP EBOOT 0x0037e764 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037e764(u32 value, s32 value2, u32 value3, u32 value4)
{
  s32 offset;
  u32 word;
  GenObj_33_j_0037e764_ptr *entry;
  word = 0x80440005;
  if ((value < 8) && ((word = 0x80440007, value3 < 0x1800001)))
  {
    offset = gen_callee_0037eb28(value);
    word = 0x80440009;
    if (offset == 0)
    {
      if ((value4 & 0x400) == 0)
      {
        if (value2 == 0)
        {
          return 0x80440006;
        }
        if (value3 == 0)
        {
          return 0x80440007;
        }
        offset = value * 0x40;
        entry = ((void *) gen_arrs32_0056fcd4) + offset;
        entry->f_0 = value2;
        *((u32 *) (((void *) gen_arru32_0056fcd8) + offset)) = value3;
        *((u32 *) (((void *) gen_arru32_0056fcec) + offset)) = value4;
        *((u32 *) (((void *) gen_arru32_0056fce0) + offset)) = 0x1000;
        *((u32 *) (((void *) gen_arru32_0056fd0c) + offset)) = 0x70;
        *((u32 *) (((void *) gen_arru32_0056fd10) + offset)) = 0;
      }
      else
      {
        if (value2 != 0)
        {
          return 0x80440006;
        }
        if (value3 != 0)
        {
          return 0x80440007;
        }
        offset = value * 0x40;
        entry = ((void *) gen_arrs32_0056fcd4) + offset;
        *((u32 *) (((void *) gen_arru32_0056fcec) + offset)) = value4;
        *((u32 *) (((void *) gen_arru32_0056fce0) + offset)) = 0x1000;
        *((u32 *) (((void *) gen_arru32_0056fd0c) + offset)) = 0x70;
        *((u32 *) (((void *) gen_arru32_0056fd10) + offset)) = 0;
        entry->f_0 = 0;
        *((u32 *) (((void *) gen_arru32_0056fcd8) + offset)) = 0;
      }
      entry->f_20 = 0;
      entry->f_1c = 0;
      entry->f_8 = 0x1000;
      entry->f_30 = 0;
      entry->f_32 = 0;
      entry->f_28 = 0;
      entry->f_2c = 0;
      entry->f_24 = 0;
      entry->f_10 = 0;
      entry->f_14 = 0;
      word = 0;
    }
  }
  return word;
}
