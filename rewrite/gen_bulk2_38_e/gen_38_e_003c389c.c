/* GT PSP EBOOT 0x003c389c - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003c389c(GenObj_38_e_arg0_b83513 *object, u32 value2, u32 value3)
{
  s32 offset;
  GenObj_38_e_003c389c_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_e_003c389c_ptr, object->f_14);
  GT_STORE_P(object->f_0 , gen_tbl_004c1258);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003c389c_1, GT_LOAD_P(GenVt_003c389c_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003c389c_1, GT_LOAD_P(GenVt_003c389c_ptr, entry->f_0)->f_c)(entry, 0, 0);
    }
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb488);
  gen_callee_00360654(object);
  return;
}
