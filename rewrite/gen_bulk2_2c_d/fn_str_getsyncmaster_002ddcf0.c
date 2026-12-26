/* GT PSP EBOOT 0x002ddcf0 - leaf helper */
#include "gen_bulk2_2c_d.h"

s32 fn_str_getsyncmaster_002ddcf0(u32 value)
{
  GenObj_2c_d_002ddcf0_tmp *entry;
  s32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d3bc);
  word = -1;
  if (entry != 0)
  {
    word = (s32) entry->f_ea;
  }
  return word;
}
