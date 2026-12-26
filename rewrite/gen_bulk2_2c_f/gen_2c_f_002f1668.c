/* GT PSP EBOOT 0x002f1668 - leaf helper */
#include "gen_bulk2_2c_f.h"

u32 gen_2c_f_002f1668(GenObj_2c_f_arg0_ecc185 *value, u32 value2)
{
  GenObj_2c_f_002f1668_tmp *entry;
  u32 word;
  entry = gen_callee_0043be50(value->f_a0, value->f_9a, value2);
  word = 0xffffffff;
  if (entry != 0)
  {
    word = entry->f_4;
  }
  return word;
}
