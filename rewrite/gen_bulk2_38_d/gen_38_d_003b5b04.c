/* GT PSP EBOOT 0x003b5b04 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003b5b04(u32 value, GenObj_38_d_arg1_57e9c9 *object2, GenObj_38_d_arg2_b293d0 *object3)
{
  GenObj_38_d_003b5b04_ptr *entry;
  u32 word;
  GenObj_38_d_003b5b04_ptr2 *entry2;
  u32 word2;
  u32 word3;
  (void) value;
  entry = gen_callee_0035e344(0x14);
  GT_STORE_P(entry->f_0 , gen_tbl_004bfd88);
  word = object3->f_0;
  word3 = object3->f_c;
  word2 = object3->f_8;
  entry->f_8 = object3->f_4;
  entry->f_4 = word;
  entry->f_c = word2;
  entry->f_10 = word3;
  entry2 = (void *) GT_LOAD_P(GenObj_38_d_003b5b04_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003b5b04_1, GT_LOAD_P(GenVt_003b5b04_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
