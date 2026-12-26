/* GT PSP EBOOT 0x0039ac60 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void *gen_38_b_nt_0039ac60(GenObj_38_b_nt_arg0_acbcb5 *value)
{
  GenObj_38_b_nt_0039ac60_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  entry = gen_callee_0035e344(0x14);
  GT_STORE_P(entry->f_0 , gen_tbl_004bcc28);
  word = value->f_4;
  word2 = value->f_8;
  word3 = value->f_c;
  entry->f_10 = value->f_10;
  entry->f_4 = word;
  entry->f_8 = word2;
  entry->f_c = word3;
  return entry;
}
