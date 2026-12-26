/* GT PSP EBOOT 0x001077ac - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001077ac(Arg0Object_9a47f2 *object)
{
  s32 offset;
  LocalView_b04_course_r2_00_001077ac_ptr *object_ptr;
  LocalView_b04_course_r2_00_001077ac_ptr2 *item_ptr;
  FUN_001073d0(object);
  item_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_001077ac_ptr2, object->ptr_100);
  if ((item_ptr != 0) && ((offset = item_ptr->s32_4, item_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_001077ac_1, GT_LOAD_P(Vtable_001077ac_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    offset = item_ptr->s32_8;
    item_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_001077ac_1, GT_LOAD_P(Vtable_001077ac_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  object_ptr = GT_LOAD_P(void, object->voidptr_2c);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001077ac_2, GT_LOAD_P(Vtable_001077ac_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_28);
    object->u32_2c = 0;
    object->u32_28 = 0;
  }
  object_ptr = GT_LOAD_P(void, object->voidptr_24);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001077ac_2, GT_LOAD_P(Vtable_001077ac_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_20);
    object->u32_24 = 0;
    object->u32_20 = 0;
  }
  object_ptr = GT_LOAD_P(void, object->voidptr_1c);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001077ac_2, GT_LOAD_P(Vtable_001077ac_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_18);
    object->u32_1c = 0;
    object->u32_18 = 0;
  }
  object_ptr = GT_LOAD_P(void, object->voidptr_14);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001077ac_2, GT_LOAD_P(Vtable_001077ac_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_10);
    object->u32_14 = 0;
    object->u32_10 = 0;
  }
  object_ptr = GT_LOAD_P(void, object->voidptr_c);
  if (object_ptr == 0)
  {
    object_ptr = GT_LOAD_P(void, object->voidptr_4);
  }
  else
  {
    GT_LOAD_FN(Vcall_001077ac_2, GT_LOAD_P(Vtable_001077ac_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_8);
    object->u32_c = 0;
    object->u32_8 = 0;
    object_ptr = GT_LOAD_P(void, object->voidptr_4);
  }
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001077ac_2, GT_LOAD_P(Vtable_001077ac_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_0);
    object->u32_0 = 0;
    object->u32_4 = 0;
  }
  return;
}
