/* GT PSP EBOOT 0x002dcd98 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_str_getmidimsgmarkerrangelo_002dcd98(u32 value)
{
  GenObj_2c_d_002dcd98_tmp *entry;
  u32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d268);
  word = 0xffffffff;
  if (entry != 0)
  {
    word = (u32) entry->f_e4;
  }
  return word;
}
