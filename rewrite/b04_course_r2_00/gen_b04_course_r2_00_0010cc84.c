/* GT PSP EBOOT 0x0010cc84 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010cc84(Arg0Object_f19fda *object)
{
  s32 offset;
  LocalView_b04_course_r2_00_0010cc84_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, object->voidptr_14);
  object->u32_10 = 0;
  object->u32_14 = 0;
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      object->u8_1 = 0;
      goto label_1;
    }
    GT_LOAD_FN(Vcall_0010cc84_1, GT_LOAD_P(Vtable_0010cc84_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      object->u8_1 = 0;
      goto label_1;
    }
    GT_LOAD_FN(Vcall_0010cc84_1, GT_LOAD_P(Vtable_0010cc84_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  object->u8_1 = 0;
  label_1:
  object->u8_0 = 0;

  return;
}
