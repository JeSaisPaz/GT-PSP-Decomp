/* GT PSP EBOOT 0x0034d6c0 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034d6c0(GenObj_33_c_arg0_e3b6fb *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  (void) value2;
  GenObj_33_c_0034d6c0_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_c_0034d6c0_ptr, object->f_c20);
  GT_STORE_P(object->f_0 , gen_tbl_004d6c58);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0034d6c0_1, GT_LOAD_P(GenVt_0034d6c0_ptr, entry->f_0)->f_4)(entry, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
