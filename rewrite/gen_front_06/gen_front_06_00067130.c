/* GT PSP EBOOT 0x00067130 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00067130(float value_float, float fvalue2, float fvalue3, GenObj_front_06_arg3_9c49a0 *value4)
{
  u32 value = gt_fpu_bits(value_float);
  GenObj_front_06_00067130_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_06_00067130_tmp, value4->f_4);
  entry->f_168 = 0;
  entry->f_164 = entry->f_174;
  entry->f_178 = fvalue3;
  entry->f_16c = value;
  entry->f_170 = fvalue2;
  if (fvalue2 <= fvalue3)
  {
    entry->f_174 = value;
  }
  entry->f_17c = entry->f_17c | 3;
  return;
}
