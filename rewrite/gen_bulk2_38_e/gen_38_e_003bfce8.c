/* GT PSP EBOOT 0x003bfce8 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bfce8(u32 value, GenObj_38_e_arg1_65bd5c *object2, GenObj_38_e_arg2_6e7c1a *object3)
{
  GenObj_38_e_003bfce8_ptr *entry;
  u32 word;
  GenObj_38_e_003bfce8_ptr2 *entry2;
  u32 word2;
  (void) value;
  entry = gen_callee_0035e344(0x14);
  GT_STORE_P(entry->f_0 , gen_tbl_004c0d00);
  word = object3->f_4;
  word2 = object3->f_8;
  entry->f_4 = object3->f_0;
  entry->f_8 = word;
  entry->f_c = word2;
  entry->f_10 = object3->f_c;
  entry2 = (void *) GT_LOAD_P(GenObj_38_e_003bfce8_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003bfce8_1, GT_LOAD_P(GenVt_003bfce8_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
