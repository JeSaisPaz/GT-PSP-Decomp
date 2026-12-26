/* GT PSP EBOOT 0x0039ab34 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void *gen_38_b_nt_0039ab34(GenObj_38_b_nt_arg0_7fdf85 *value)
{
  GenObj_38_b_nt_0039ab34_ptr *entry;
  u32 word;
  u32 word2;
  entry = gen_callee_0035e344(0x14);
  GT_STORE_P(entry->f_0 , gen_tbl_004bcdf8);
  word = value->f_4;
  word2 = value->f_c;
  entry->f_8 = value->f_8;
  entry->f_4 = word;
  entry->f_c = word2;
  entry->f_10 = value->f_10;
  return entry;
}
