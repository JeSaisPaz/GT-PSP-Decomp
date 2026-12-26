/* GT PSP EBOOT 0x0006e5e4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006e5e4(float fvalue, float fvalue2, float value3_float, GenObj_front_06_arg3_2a1fc6 *value4, s8 value5)
{
  u32 value3 = gt_fpu_bits(value3_float);
  GenObj_front_06_0006e5e4_tmp *entry;
  if (value5 == '\0')
  {
    entry = GT_LOAD_P(GenObj_front_06_0006e5e4_tmp, value4->f_5c);
    entry->f_2c = 0x3f800000;
    entry->f_30 = 0;
    entry->f_44 = entry->f_44 & 0xfffffffc;
    entry->f_34 = entry->f_2c;
    entry->f_38 = GenBitsF32((u32) entry->f_30);
    entry->f_3c = entry->f_2c;
    entry->f_40 = GenBitsF32((u32) entry->f_30);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front_06_0006e5e4_tmp, value4->f_5c);
    entry->f_2c = 0;
    entry->f_30 = 0;
    entry->f_44 = entry->f_44 & 0xfffffffc;
    entry->f_34 = entry->f_2c;
    entry->f_38 = GenBitsF32((u32) entry->f_30);
    entry->f_3c = entry->f_2c;
    entry->f_40 = GenBitsF32((u32) entry->f_30);
    GT_LOAD_P(GenObj_front_06_0006e5e4_tmp, value4->f_5c)->f_28 = value3;
    entry = GT_LOAD_P(GenObj_front_06_0006e5e4_tmp, value4->f_5c);
    entry->f_30 = 0;
    entry->f_2c = entry->f_3c;
    entry->f_40 = fvalue2;
    entry->f_34 = 0x3f800000;
    entry->f_38 = fvalue;
    if (fvalue <= fvalue2)
    {
      entry->f_3c = 0x3f800000;
    }
    entry->f_44 = entry->f_44 | 3;
  }
  gen_callee_c9d874_0006e548(GT_LOAD_P(GenObj_front_06_0006e5e4_tmp, value4->f_5c), ((void *) value4) + 0xc);
  return;
}
