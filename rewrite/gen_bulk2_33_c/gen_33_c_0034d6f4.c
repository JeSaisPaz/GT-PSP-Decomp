/* GT PSP EBOOT 0x0034d6f4 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034d6f4(GenObj_33_c_arg0_37c3bc *object, u32 value2, u32 value3)
{
  GenObj_33_c_0034d6f4_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_c_0034d6f4_ptr, object->f_c20);
  GT_STORE_P(object->f_0 , gen_tbl_004d6c58);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0034d6f4_1, GT_LOAD_P(GenVt_0034d6f4_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  }
  gen_callee_00360654(object);
  return;
}
