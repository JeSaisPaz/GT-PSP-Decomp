/* GT PSP EBOOT 0x0039b094 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_0039b094(u32 value, GenObj_38_b_nt_arg1_dd72c1 *object2, GenObj_38_b_nt_arg2_5f8e73 *object3)
{
  GenObj_38_b_nt_0039b094_ptr *entry;
  u32 word;
  GenObj_38_b_nt_0039b094_ptr2 *entry2;
  u32 word2;
  (void) value;
  entry = gen_callee_0035e344(0x10);
  GT_STORE_P(entry->f_0 , gen_tbl_004bcd38);
  word = object3->f_0;
  word2 = object3->f_4;
  entry->f_c = object3->f_8;
  entry->f_4 = word;
  entry->f_8 = word2;
  entry2 = (void *) GT_LOAD_P(GenObj_38_b_nt_0039b094_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0039b094_1, GT_LOAD_P(GenVt_0039b094_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
