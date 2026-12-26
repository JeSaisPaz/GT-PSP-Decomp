/* GT PSP EBOOT 0x0010da20 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010da20(Arg0Object_855568 *object, Arg1Object_6c583b *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  u32 word;
  s32 offset;
  LocalView_b04_course_r2_00_0010da20_ptr *object_ptr;
  LocalView_b04_course_r2_00_0010da20_ptr2 *item_ptr;
  LocalView_b04_course_r2_00_0010da20_ptr3 *node_ptr;
  object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_0010da20_ptr, object->ptr_4);
  word = object->u32_0;
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  object2->u32_0 = word;
  node_ptr = (void *) (&object2->ptr_4);
  if (((void *) object_ptr) == ((void *) GT_LOAD_P(LocalView_b04_course_r2_00_0010da20_ptr3, object2->ptr_4)))
    goto label_1;
  if (object_ptr == 0)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_b04_course_r2_00_0010da20_ptr, node_ptr->ptr_0);
  }
  else
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
    item_ptr = (void *) GT_LOAD_P(LocalView_b04_course_r2_00_0010da20_ptr, node_ptr->ptr_0);
  }
  if (item_ptr != 0)
  {
    offset = item_ptr->s32_4;
    item_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(node_ptr->ptr_0 , object_ptr);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_0010da20_1, GT_LOAD_P(Vtable_0010da20_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    offset = item_ptr->s32_8;
    item_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(node_ptr->ptr_0 , object_ptr);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_0010da20_1, GT_LOAD_P(Vtable_0010da20_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
  }
  GT_STORE_P(node_ptr->ptr_0 , object_ptr);
  label_1:
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0010da20_1, GT_LOAD_P(Vtable_0010da20_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010da20_1, GT_LOAD_P(Vtable_0010da20_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }

  return;
}
