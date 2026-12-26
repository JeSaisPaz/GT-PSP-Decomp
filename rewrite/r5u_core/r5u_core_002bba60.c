/* GT PSP EBOOT 0x002bba60 - leaf helper */
#include "r5u_core.h"

void r5u_core_002bba60(R5uObj_002bba60_object2 *object2, float fvalue, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, float fvalue8, float fvalue9, float fvalue10)
{
  GT_LOAD_FN(R5uVfn_002bba60_1, GT_LOAD_P(R5uVt_002bba60_object2, object2->f_0)->f_48)(object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), value6, value7, fvalue, fvalue8, fvalue9, fvalue10);
  GT_LOAD_FN(R5uVfn_002bba60_2, GT_LOAD_P(R5uVt_002bba60_object2, object2->f_0)->f_44)(object2);
  GT_LOAD_FN(R5uVfn_002bba60_3, GT_LOAD_P(R5uVt_002bba60_object2, object2->f_0)->f_28)(object2, fvalue);
}
