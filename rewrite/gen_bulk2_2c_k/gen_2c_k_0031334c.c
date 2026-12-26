/* GT PSP EBOOT 0x0031334c - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_0031334c(GenObj_2c_k_arg0_787491 *value)
{
  GenObj_2c_k_0031334c_tmp *entry;
  u32 word;
  entry = ((void *) value) + (value->f_1874 * 8);
  word = entry->f_1864;
  value->f_19e8 = entry->f_1868;
  value->f_19e4 = word;
  return gen_callee_00324c74(((void *) value) + 0x192c);
}
