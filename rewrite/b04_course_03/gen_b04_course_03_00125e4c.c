/* GT PSP EBOOT 0x00125e4c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00125e4c(Arg0Object_44dc64 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_00125e4c_1, GT_LOAD_P(Vtable_00125e4c_object, object->ptr_0)->ptr_10)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  if (state == 0)
  {
    GT_LOAD_FN(Vcall_00125e4c_2, GT_LOAD_P(Vtable_00125e4c_object, object->ptr_0)->ptr_18)(object);
    return;
  }
  return;
}
