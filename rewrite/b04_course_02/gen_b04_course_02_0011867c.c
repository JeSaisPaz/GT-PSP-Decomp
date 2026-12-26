/* GT PSP EBOOT 0x0011867c - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011867c(Arg0Object_9927a5 *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  LocalView_b04_course_02_0011867c_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_b04_course_02_0011867c_ptr, value->ptr_1fc);
  if (object_ptr == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0011867c_1, GT_LOAD_P(Vtable_0011867c_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
