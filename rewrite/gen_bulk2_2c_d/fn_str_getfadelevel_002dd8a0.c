/* GT PSP EBOOT 0x002dd8a0 - leaf helper */
#include "gen_bulk2_2c_d.h"

float fn_str_getfadelevel_002dd8a0(u32 value)
{
  GenObj_2c_d_002dd8a0_tmp *entry;
  float fvalue;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d2fc);
  fvalue = 0.0f;
  if (entry != 0)
  {
    fvalue = ((float) ((s32) entry->f_2a)) * gen_data_004b2100;
  }
  return fvalue;
}
