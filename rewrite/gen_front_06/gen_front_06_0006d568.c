/* GT PSP EBOOT 0x0006d568 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006d568(float value_float, float fvalue2, float fvalue3, GenObj_front_06_arg3_10d34a *value4)
{
  u32 value = gt_fpu_bits(value_float);
  GenObj_front_06_0006d568_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_06_0006d568_tmp, value4->f_c);
  if (!((fvalue3) < (fvalue2)))
  {
    entry->f_c = value;
    entry->f_10 = 0;
    entry->f_24 = entry->f_24 & 0xfffffffc;
    entry->f_14 = entry->f_c;
    entry->f_18 = GenBitsF32((u32) entry->f_10);
    entry->f_1c = entry->f_c;
    entry->f_20 = GenBitsF32((u32) entry->f_10);
    return;
  }
  entry->f_20 = fvalue3;
  entry->f_14 = value;
  entry->f_18 = fvalue2;
  entry->f_24 = entry->f_24 | 3;
  entry->f_c = entry->f_1c;
  entry->f_10 = 0;
  return;
}
