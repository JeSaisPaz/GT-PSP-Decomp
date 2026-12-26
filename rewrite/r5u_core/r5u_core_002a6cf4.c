/* GT PSP EBOOT 0x002a6cf4 - leaf helper */
#include "r5u_core.h"

void r5u_core_002a6cf4(u32 value, R5uObj_002a6cf4_object2 *object2)
{
  R5uObj_002a6cf4_ptr *entry;
  u32 result;
  R5uObj_002a6cf4_ptr2 *entry2;
  u32 result2;
  entry = (void *) GT_LOAD_P(R5uObj_002a6cf4_ptr2, object2->f_0);
  if (entry == 0)
  {
    r5u_callee_002a6b6c(value, GT_LOAD_P(void, r5u_ptr_004db804));
    return;
  }
  result = GT_LOAD_FN(R5uVfn_002a6cf4_1, GT_LOAD_P(R5uVt_002a6cf4_ptr, entry->f_0)->f_ec)(entry, gt_u32_from_ptr(object2));
  entry = r5u_callee_002a5ac8(value, result);
  entry2 = GT_LOAD_P(R5uObj_002a6cf4_ptr2, object2->f_0);
  if (entry2 == 0)
  {
    r5u_callee_00257b7c(r5u_str_004af0b8);
  }
  result2 = GT_LOAD_FN(R5uVfn_002a6cf4_1, GT_LOAD_P(R5uVt_002a6cf4_ptr2, entry2->f_0)->f_ec)(entry2, 0);
  r5u_callee2_002a6b6c(value, result2);
  GT_LOAD_FN(R5uVfn_002a6cf4_2, GT_LOAD_P(R5uVt_002a6cf4_ptr, entry->f_0)->f_8)(entry, value, object2);
  return;
}
