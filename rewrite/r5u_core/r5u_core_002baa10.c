/* GT PSP EBOOT 0x002baa10 - leaf helper */
#include "r5u_core.h"

void r5u_core_002baa10(R5uObj_002baa10_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  if (object == 0)
  {
    return;
  }
  GT_LOAD_FN(R5uVfn_002baa10_1, GT_LOAD_P(R5uVt_002baa10_object, object->f_0)->f_8)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
