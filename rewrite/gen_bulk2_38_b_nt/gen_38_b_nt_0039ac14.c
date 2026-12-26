/* GT PSP EBOOT 0x0039ac14 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void *gen_38_b_nt_0039ac14(GenObj_38_b_nt_arg0_e21b16 *value)
{
  GenObj_38_b_nt_0039ac14_ptr *entry;
  u32 word;
  u32 word2;
  entry = gen_callee_0035e344(0x10);
  GT_STORE_P(entry->f_0 , gen_tbl_004bcd38);
  word = value->f_4;
  word2 = value->f_8;
  entry->f_c = value->f_c;
  entry->f_4 = word;
  entry->f_8 = word2;
  return entry;
}
