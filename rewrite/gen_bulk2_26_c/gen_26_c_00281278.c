/* GT PSP EBOOT 0x00281278 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00281278(GenObj_26_c_arg0_937374 *object, u32 value2, u32 value3, float fvalue4)
{
  GenObj_26_c_00281278_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_c_00281278_ptr, object->f_14);
  GT_STORE_P(object->f_0 , gen_tbl_004baa58);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00281278_1, GT_LOAD_P(GenVt_00281278_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
  }
  return gen_callee_002740b0(object);
}
