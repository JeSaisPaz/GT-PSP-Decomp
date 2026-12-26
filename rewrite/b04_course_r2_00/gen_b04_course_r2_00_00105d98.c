/* GT PSP EBOOT 0x00105d98 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00105d98(Arg0Object_f401fd *value)
{
  s32 offset;
  LocalView_b04_course_r2_00_00105d98_ptr *object_ptr;
  if (value->s32_8 == 0)
  {
    object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00105d98_ptr, value->ptr_c);
  }
  else
  {
    FUN_002f4ab0(value->s32_8, 0);
    object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00105d98_ptr, value->ptr_c);
  }
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00105d98_ptr, value->ptr_4);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_00105d98_1, GT_LOAD_P(Vtable_00105d98_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00105d98_ptr, value->ptr_4);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_00105d98_1, GT_LOAD_P(Vtable_00105d98_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00105d98_ptr, value->ptr_4);
  label_1:
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_00105d98_1, GT_LOAD_P(Vtable_00105d98_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_00105d98_1, GT_LOAD_P(Vtable_00105d98_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      return;
    }
  }

  return;
}
