/* GT PSP EBOOT 0x003bf5d4 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bf5d4(u32 value, GenObj_38_e_arg1_baa5d9 *object2, GenObj_38_e_arg2_cd63f9 *object3)
{
  GenObj_38_e_003bf5d4_ptr *entry;
  GenObj_38_e_003bf5d4_ptr2 *entry2;
  u32 word;
  (void) value;
  entry = gen_callee_0035e344(0x10);
  GT_STORE_P(entry->f_0 , gen_tbl_004c1148);
  word = object3->f_4;
  entry->f_8 = object3->f_0;
  entry->f_c = word;
  entry2 = (void *) GT_LOAD_P(GenObj_38_e_003bf5d4_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003bf5d4_1, GT_LOAD_P(GenVt_003bf5d4_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
