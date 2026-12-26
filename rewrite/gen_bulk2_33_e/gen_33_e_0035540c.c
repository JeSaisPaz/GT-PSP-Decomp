/* GT PSP EBOOT 0x0035540c - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_0035540c(GenObj_33_e_arg0_664b3c *value)
{
  GenObj_33_e_0035540c_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  word = value->f_114;
  word2 = value->f_120;
  word3 = value->f_124;
  entry = GT_LOAD_P(GenObj_33_e_0035540c_ptr, value->f_5c);
  entry->f_0 = (value->f_110 >> 8) | 0x42000000;
  entry->f_4 = (word >> 8) | 0x43000000;
  entry->f_8 = (word2 >> 8) | 0x45000000;
  entry->f_c = (word3 >> 8) | 0x46000000;
  GT_STORE_P(value->f_5c , ((void *) entry) + 0x10);
  return;
}
