/* GT PSP EBOOT 0x003bf1fc - leaf helper */
#include "gen_bulk2_38_e.h"

void *gen_38_e_003bf1fc(GenObj_38_e_arg0_acbcb5 *value)
{
  GenObj_38_e_003bf1fc_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  entry = gen_callee_0035e344(0x14);
  GT_STORE_P(entry->f_0 , gen_tbl_004c0458);
  word = value->f_4;
  word2 = value->f_8;
  word3 = value->f_c;
  entry->f_10 = value->f_10;
  entry->f_4 = word;
  entry->f_8 = word2;
  entry->f_c = word3;
  return entry;
}
