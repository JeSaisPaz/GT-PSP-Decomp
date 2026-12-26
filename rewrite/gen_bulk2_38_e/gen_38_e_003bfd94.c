/* GT PSP EBOOT 0x003bfd94 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bfd94(u32 value, GenObj_38_e_arg1_8c58fc *object2, GenObj_38_e_arg2_1180e7 *object3)
{
  GenObj_38_e_003bfd94_ptr *entry;
  u32 word;
  GenObj_38_e_003bfd94_ptr2 *entry2;
  u32 word2;
  u32 word3;
  u32 word4;
  (void) value;
  entry = gen_callee_0035e344(0x18);
  GT_STORE_P(entry->f_0 , gen_tbl_004c0970);
  word = object3->f_0;
  word4 = object3->f_10;
  word2 = object3->f_8;
  word3 = object3->f_c;
  entry->f_8 = object3->f_4;
  entry->f_4 = word;
  entry->f_c = word2;
  entry->f_10 = word3;
  entry->f_14 = word4;
  entry2 = (void *) GT_LOAD_P(GenObj_38_e_003bfd94_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003bfd94_1, GT_LOAD_P(GenVt_003bfd94_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
