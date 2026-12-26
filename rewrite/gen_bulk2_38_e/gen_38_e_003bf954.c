/* GT PSP EBOOT 0x003bf954 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bf954(u32 value, GenObj_38_e_arg1_ed2a9e *object2, u8 *object3)
{
  GenObj_38_e_003bf954_ptr *entry;
  GenObj_38_e_003bf954_ptr2 *entry2;
  (void) value;
  entry = gen_callee_0035e344(8);
  GT_STORE_P(entry->f_0 , gen_tbl_004c0f98);
  entry->f_4 = *object3;
  entry2 = (void *) GT_LOAD_P(GenObj_38_e_003bf954_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003bf954_1, GT_LOAD_P(GenVt_003bf954_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
