/* GT PSP EBOOT 0x00105fc8 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00105fc8(Arg0Object_6be302 *object, Arg2Object_9c1883 *object2, Arg2Object_9c1883 *object3)
{
  s32 offset;
  LocalView_b04_course_r2_00_00105fc8_ptr *object_ptr;
  LocalView_b04_course_r2_00_00105fc8_tmp2 *item_ptr;
  LocalView_b04_course_r2_00_00105fc8_ptr2 *node_ptr;
  node_ptr = (void *) (&object->ptr_4);
  object->u32_0 = object3->u32_0;
  item_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00105fc8_tmp2, object3->ptr_4);
  if (((void *) item_ptr) != GT_LOAD_P(LocalView_b04_course_r2_00_00105fc8_ptr2, object->ptr_4))
  {
    if (item_ptr != 0)
    {
      item_ptr->s32_4 = item_ptr->s32_4 + 1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_b04_course_r2_00_00105fc8_tmp2, node_ptr->ptr_0);
    if (object_ptr == 0)
    {
      label_1:
      GT_STORE_P(node_ptr->ptr_0 , item_ptr);

    }
    else
    {
      offset = object_ptr->s32_4;
      object_ptr->s32_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_00105fc8_1, GT_LOAD_P(Vtable_00105fc8_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, object2, object3);
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_00105fc8_1, GT_LOAD_P(Vtable_00105fc8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
          goto label_1;
        }
        GT_STORE_P(node_ptr->ptr_0 , item_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , item_ptr);
      }
    }
  }
  object->u32_8 = object2->u32_0;
  item_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00105fc8_tmp2, object2->ptr_4);
  node_ptr = (void *) (&object->ptr_c);
  if (((void *) item_ptr) == GT_LOAD_P(LocalView_b04_course_r2_00_00105fc8_ptr2, object->ptr_c))
    goto label_2;
  if (item_ptr == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_b04_course_r2_00_00105fc8_tmp2, node_ptr->ptr_0);
  }
  else
  {
    item_ptr->s32_4 = item_ptr->s32_4 + 1;
    object_ptr = (void *) GT_LOAD_P(LocalView_b04_course_r2_00_00105fc8_tmp2, node_ptr->ptr_0);
  }
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(node_ptr->ptr_0 , item_ptr);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_00105fc8_1, GT_LOAD_P(Vtable_00105fc8_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(node_ptr->ptr_0 , item_ptr);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_00105fc8_1, GT_LOAD_P(Vtable_00105fc8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
  }
  GT_STORE_P(node_ptr->ptr_0 , item_ptr);
  label_2:
  if (object->u32_8 == 0)
  {
    return;
  }

  FUN_002f58f0(object->u32_8, object->u32_0);
  FUN_0670_002f5010(object->u32_8, 0);
  return;
}
