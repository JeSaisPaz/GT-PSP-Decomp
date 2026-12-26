/* GT PSP EBOOT 0x002ddcbc - leaf helper */
#include "gen_bulk2_2c_d.h"

void *fn_str_setsyncmaster_002ddcbc(u32 value, u16 value2)
{
  GenObj_2c_d_002ddcbc_tmp *entry;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d3ac);
  if (entry != 0)
  {
    entry->f_ea = value2;
  }
  return entry;
}
