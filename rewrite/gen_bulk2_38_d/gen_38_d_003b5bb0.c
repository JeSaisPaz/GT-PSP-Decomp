/* GT PSP EBOOT 0x003b5bb0 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003b5bb0(u32 value, GenObj_38_d_arg1_afc360 *object2, u32 *object3)
{
  GenObj_38_d_003b5bb0_ptr *entry;
  GenObj_38_d_003b5bb0_ptr2 *entry2;
  (void) value;
  entry = gen_callee_0035e344(8);
  GT_STORE_P(entry->f_0 , gen_tbl_004bfcc8);
  entry->f_4 = *object3;
  entry2 = (void *) GT_LOAD_P(GenObj_38_d_003b5bb0_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003b5bb0_1, GT_LOAD_P(GenVt_003b5bb0_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
