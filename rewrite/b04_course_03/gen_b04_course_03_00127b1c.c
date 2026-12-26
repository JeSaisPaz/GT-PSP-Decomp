/* GT PSP EBOOT 0x00127b1c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127b1c(Arg0Object_5ed316 *value, u32 value2)
{
  LocalView_b04_course_03_00127b1c_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_03_00127b1c_ptr, value->ptr_260)->voidptr_0);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_00127b1c_1, GT_LOAD_P(Vtable_00127b1c_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr, GT_LOAD_P(LocalView_b04_course_03_NestedView_00127b1c_2, value->ptr_60)->u16_2, value2, (LocalView_b04_course_03_NestedView_00127b1c_1 *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_00127b1c_ptr, value->ptr_260)) + 92));
    GT_STORE_P(value->ptr_6c , (void *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_00127b1c_ptr, value->ptr_260)) + 0x5c));
  }
  return;
}
