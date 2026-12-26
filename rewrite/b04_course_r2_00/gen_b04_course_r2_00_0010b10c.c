/* GT PSP EBOOT 0x0010b10c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010b10c(Arg0Object_5fe461 *value)
{
  s32 offset;
  LocalView_b04_course_r2_00_0010b10c_ptr *object_ptr;
  FUN_0010afc0(value);
  object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_0010b10c_ptr, value->ptr_4);
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0010b10c_1, GT_LOAD_P(Vtable_0010b10c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010b10c_1, GT_LOAD_P(Vtable_0010b10c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      return;
    }
  }
  return;
}
