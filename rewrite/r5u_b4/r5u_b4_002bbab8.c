/* GT PSP EBOOT 0x002bbab8 - dispatch slot 0x34 or 0x00 by state byte */
#include "r5u_b4.h"

void *r5u_b4_002bbab8(R5uB4Obj_002bbab8 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  if (object->f_5d == 0)
  {
    return GT_LOAD_FN(GtFn_R5uB4Vt_002bbab8_f_34, GT_LOAD_P(R5uB4Vt_002bbab8, object->f_0)->f_34)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue7, value6);
  }
  else
  {
    return GT_LOAD_FN(GtFn_R5uB4Vt_002bbab8_f_0, GT_LOAD_P(R5uB4Vt_002bbab8, object->f_0)->f_0)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6, fvalue7);
  }
}
