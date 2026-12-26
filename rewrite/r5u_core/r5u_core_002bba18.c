/* GT PSP EBOOT 0x002bba18 - leaf helper */
#include "r5u_core.h"

void r5u_core_002bba18(R5uObj_002bba18_value *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  R5uObj_002bba18_ptr *entry;
  entry = GT_LOAD_P(R5uObj_002bba18_ptr, value->f_58);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(R5uVfn_002bba18_1, GT_LOAD_P(R5uVt_002bba18_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
