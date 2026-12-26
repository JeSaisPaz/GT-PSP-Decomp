/* GT PSP EBOOT 0x002dd8e0 - leaf helper */
#include "gen_bulk2_2c_d.h"

float fn_str_getfadepos_002dd8e0(u32 value)
{
  GenObj_2c_d_002dd8e0_tmp *entry;
  float fvalue;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d30c);
  fvalue = 0.0f;
  if ((entry != 0) && ((fvalue = gen_data_004b2104, entry->f_34 != 0.0f)))
  {
    fvalue = entry->f_30 / entry->f_34;
  }
  return fvalue;
}
