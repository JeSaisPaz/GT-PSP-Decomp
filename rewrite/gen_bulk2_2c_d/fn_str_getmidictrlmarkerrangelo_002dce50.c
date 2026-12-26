/* GT PSP EBOOT 0x002dce50 - leaf helper */
#include "gen_bulk2_2c_d.h"

s32 fn_str_getmidictrlmarkerrangelo_002dce50(u32 value)
{
  GenObj_2c_d_002dce50_tmp *entry;
  s32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d2b0);
  word = -1;
  if (entry != 0)
  {
    word = (s32) entry->f_e6;
  }
  return word;
}
