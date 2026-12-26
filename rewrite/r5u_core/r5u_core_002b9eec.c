/* GT PSP EBOOT 0x002b9eec - leaf helper */
#include "r5u_core.h"

void *r5u_core_002b9eec(R5uObj_002b9eec_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  R5uFrame_002b9eec frame;
  frame.f_18 = value3;
  frame.f_14 = value4;
  frame.f_10 = value5;
  frame.f_c = value6;
  frame.f_8 = value7;
  frame.f_4 = value8;
  return GT_LOAD_FN(R5uVfn_002b9eec_1, GT_LOAD_P(R5uVt_002b9eec_object, object->f_0)->f_10)(object, value2, &frame.f_18, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6));
}
