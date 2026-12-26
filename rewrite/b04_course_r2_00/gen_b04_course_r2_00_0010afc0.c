/* GT PSP EBOOT 0x0010afc0 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010afc0(Arg0Object_5d202b *object)
{
  s32 offset;
  LocalView_b04_course_r2_00_0010afc0_ptr *object_ptr;
  if (object->u32_8 != 0)
  {
    offset = object->u32_8;
    object->u32_8 = 0;
    FUN_fix7dea33_002b8584(offset);
    object_ptr = GT_LOAD_P(void, object->voidptr_4);
    object->u32_0 = 0;
    object->u32_4 = 0;
    if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
    {
      GT_LOAD_FN(Vcall_0010afc0_1, GT_LOAD_P(Vtable_0010afc0_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010afc0_1, GT_LOAD_P(Vtable_0010afc0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        return;
      }
    }
  }
  return;
}
