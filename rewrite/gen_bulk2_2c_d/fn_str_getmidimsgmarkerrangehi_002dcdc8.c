/* GT PSP EBOOT 0x002dcdc8 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_str_getmidimsgmarkerrangehi_002dcdc8(u32 value)
{
  GenObj_2c_d_002dcdc8_tmp *entry;
  u32 word;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d280);
  word = 0xffffffff;
  if (entry != 0)
  {
    word = (u32) entry->f_e5;
  }
  return word;
}
