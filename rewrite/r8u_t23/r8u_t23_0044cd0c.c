/* GT PSP EBOOT 0x0044cd0c - leaf helper */
#include "r8u_t23.h"

void r8u_t23_0044cd0c(GenObj_t23_arg0_eb70b0 *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  s32 offset;
  GenObj_t23_0044cd0c_ptr *entry;
  entry = GT_LOAD_P(GenObj_t23_0044cd0c_ptr, object->f_4);
  GT_STORE_P(object->f_0 , gen_tbl_004d68f8);
  if ((entry == 0) || ((offset = entry->f_4, entry->f_4 = offset + (-1), (offset + (-1)) != 0)))
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0044cd0c_1, GT_LOAD_P(GenVt_0044cd0c_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
