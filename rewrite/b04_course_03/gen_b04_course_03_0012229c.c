/* GT PSP EBOOT 0x0012229c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_0012229c(Arg0Object_e058fc *object, u32 value2, u32 value3)
{
  LocalView_b04_course_03_0012229c_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, object->voidptr_4);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2110);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0012229c_1, GT_LOAD_P(Vtable_0012229c_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
    object->u32_4 = 0;
  }
  FUN_00360654(object);
  return;
}
