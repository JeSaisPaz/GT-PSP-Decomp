/* GT PSP EBOOT 0x0039ad9c - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void *gen_38_b_nt_0039ad9c(GenObj_38_b_nt_arg0_4820dd *value)
{
  GenObj_38_b_nt_0039ad9c_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  entry = gen_callee_0035e344(0x20);
  GT_STORE_P(entry->f_0 , gen_tbl_004bc308);
  word = value->f_4;
  word2 = value->f_8;
  word3 = value->f_c;
  word4 = value->f_10;
  word5 = value->f_14;
  word6 = value->f_18;
  entry->f_1c = value->f_1c;
  entry->f_4 = word;
  entry->f_8 = word2;
  entry->f_c = word3;
  entry->f_10 = word4;
  entry->f_14 = word5;
  entry->f_18 = word6;
  return entry;
}
