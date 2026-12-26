/* GT PSP EBOOT 0x00122250 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00122250(Arg0Object_e058fc *object, u32 value2, u32 value3, float fvalue4)
{
  LocalView_b04_course_03_00122250_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, object->voidptr_4);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2110);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_00122250_1, GT_LOAD_P(Vtable_00122250_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
    object->u32_4 = 0;
  }
  return;
}
