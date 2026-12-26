/* GT PSP EBOOT 0x002f5e88 - leaf helper */
#include "gen_bulk2_2c_g.h"
#include "../include/gt_fpu.h"

u32 gen_2c_g_002f5e88(GenObj_2c_g_arg0_6da098 *value, u32 value2, u32 value3, s32 value4)
{
  GenFrame_002f5e88 frame;
  u16 word;
  GenObj_2c_g_002f5e88_tmp *entry;
  u32 result;
  if (value2 < value->f_10)
  {
    entry = (void *)((u8 *) GT_LOAD_P(GenObj_2c_g_002f5e88_tmp, value->f_30) + (value2 * 0x30));
    word = entry->f_2e;
    if ((((word & 4) == 0) || (value4 != 2)) && (((word & 8) == 0) || (value4 != 1)))
    {
      frame.f_2c = gt_fpu_bits(gen_callee_002f4cac(entry));
      frame.f_28 = 0;
      frame.f_30 = value4;
      result = gen_callee_0043f6f4(value, &frame.f_30, value2, value3, value4);
      return result;
    }
  }
  return 0;
}
