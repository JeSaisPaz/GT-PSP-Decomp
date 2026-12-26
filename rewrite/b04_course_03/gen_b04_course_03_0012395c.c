/* GT PSP EBOOT 0x0012395c - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_0012395c(Arg0Object_09d428 *value)
{
  LocalView_b04_course_03_0012395c_ptr *object_ptr;
  u32 result;
  object_ptr = FUN_91c7_001237b4(value);
  result = GT_LOAD_FN(Vcall_0012395c_1, GT_LOAD_P(Vtable_0012395c_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr);
  return result & (~(*((u32 *) (((u8 *) gen_arru32_004d9d6c) + (value->s32_1fc0 * 4)))));
}
