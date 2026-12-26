/* GT PSP EBOOT 0x002812c4 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_002812c4(GenObj_26_c_arg0_4a9e30 *object, u32 value2, u32 value3)
{
  GenObj_26_c_002812c4_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_c_002812c4_ptr, object->f_14);
  GT_STORE_P(object->f_0 , gen_tbl_004baa58);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_002812c4_1, GT_LOAD_P(GenVt_002812c4_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  }
  gen_callee_002740b0(object);
  gen_callee2_00331254(object, 0x18, 4);
  return;
}
