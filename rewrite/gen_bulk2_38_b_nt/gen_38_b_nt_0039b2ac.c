/* GT PSP EBOOT 0x0039b2ac - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_0039b2ac(u32 value, GenObj_38_b_nt_arg1_6b417d *object2, GenObj_38_b_nt_arg2_7ccd7f *object3)
{
  GenObj_38_b_nt_0039b2ac_ptr *entry;
  u32 word;
  GenObj_38_b_nt_0039b2ac_ptr2 *entry2;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  (void) value;
  entry = gen_callee_0035e344(0x20);
  GT_STORE_P(entry->f_0 , gen_tbl_004bc5f8);
  word = object3->f_0;
  word6 = object3->f_18;
  word2 = object3->f_8;
  word3 = object3->f_c;
  word4 = object3->f_10;
  word5 = object3->f_14;
  entry->f_8 = object3->f_4;
  entry->f_4 = word;
  entry->f_c = word2;
  entry->f_10 = word3;
  entry->f_14 = word4;
  entry->f_18 = word5;
  entry->f_1c = word6;
  entry2 = (void *) GT_LOAD_P(GenObj_38_b_nt_0039b2ac_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0039b2ac_1, GT_LOAD_P(GenVt_0039b2ac_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
