/* GT PSP EBOOT 0x00324768 - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_00324768(Arg0Object_a8850b *object)
{
  s32 offset;
  s32 state;
  u8 status;
  u32 delta;
  u32 distance;
  u8 *aux_ptr;
  u8 *temp_ptr;
  LocalView_p2r9g_b12_00_00324768_ptr3 *object_ptr;
  s32 stride;
  object->u8_98 = 0;
  status = '\0';
  if (object->u8_56 != '\0')
  {
    offset = GT_LOAD_FN(Vcall_00324768_1, GT_LOAD_P(Vtable_00324768_object, object->ptr_0)->ptr_8)(object);
    if (offset == 0)
    {
      return 0;
    }
    FUN_003232a0(object);
    status = object->u8_56;
  }
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
  offset = object->s32_8c;
  object->s32_30 = *((s32 *) (((u8 *) gen_arrs32_0048f798) + (object->s32_4 * 4)));
  stride = object->s32_68;
  distance = object->s32_6c;
  object_ptr = (void *) temp_ptr;
  if (status != '\0')
  {
    state = object->s32_8;
    object->u8_56 = 0;
    if (state == 2)
    {
      if (offset < 2)
      {
        offset = GT_LOAD_P(Vtable_00324768_object, object->ptr_0);
        goto label_1;
      }
      FUN_00323e00(object, temp_ptr);
      object_ptr = (LocalView_p2r9g_b12_00_00324768_ptr3 *) (temp_ptr + 2);
    }
    else
      if (state == 3)
    {
      if (offset < 8)
      {
        offset = GT_LOAD_P(Vtable_00324768_object, object->ptr_0);
        goto label_1;
      }
      FUN_003246bc(object, temp_ptr);
      object_ptr = (LocalView_p2r9g_b12_00_00324768_ptr3 *) (temp_ptr + 8);
    }
    else
    {
      if (state != 1)
      {
        delta = object->s32_60;
        goto label_2;
      }
      if (offset < 10)
      {
        offset = GT_LOAD_P(Vtable_00324768_object, object->ptr_0);
        goto label_1;
      }
      FUN_00324704(object, temp_ptr, object->s32_c);
      object_ptr = (LocalView_p2r9g_b12_00_00324768_ptr3 *) (temp_ptr + 10);
    }
  }
  do
  {
    delta = object->s32_60;
    label_2:
    if (0xfffd < (delta - 1))
    {
      delta = 0xffff;
    }

    object->s32_5c = stride;
    object->u8_58 = 0;
    if ((object->u8_57 == '\0') || ((object->u8_58 = distance <= delta, distance <= delta)))
    {
      delta = distance;
    }
    object->s32_64 = delta;
      GT_STORE_P(object->ptr_7c , gt_ptr_from_u32(gt_u32_from_ptr(temp_ptr) + (u32) (offset - ((s32) ((__INTPTR_TYPE__) object_ptr)))));
    GT_STORE_P(object->ptr_74 , (void *) object_ptr);
    state = FUN_00324524(object);
    if (state == 0)
    {
      offset = GT_LOAD_P(Vtable_00324768_object, object->ptr_0);
      goto label_1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00324768_ptr3, object->ptr_80);
    distance = distance - object->s32_64;
    object->s8_90 = (s8) object->u8_84;
    stride = stride + object->s32_64;
  }
  while (distance != 0);
  object->s32_70 = object->s32_70 + object->s32_6c;
      GT_STORE_P(object->ptr_7c , gt_ptr_from_u32(gt_u32_from_ptr(temp_ptr) + (u32) (offset - ((s32) ((__INTPTR_TYPE__) object_ptr)))));
  GT_STORE_P(object->ptr_74 , (void *) object_ptr);
  if (((s8) object->u8_58) != '\0')
  {
    FUN_00323874(object, 0);
    stride = FUN_0032397c(object);
    if (stride == 0)
    {
      offset = GT_LOAD_P(Vtable_00324768_object, object->ptr_0);
      goto label_1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00324768_ptr3, object->ptr_80);
  }
  aux_ptr = (void *) object_ptr;
  if (object->s32_8 == 1)
  {
    stride = FUN_00325e88(object->s32_a0, GT_LOAD_P(void, object->voidptr_68), object->s32_6c);
    object->s32_a0 = stride;
    if (((s8) object->u8_58) != '\0')
    {
      if (((s32) ((gt_u32_from_ptr(temp_ptr) + (u32) (offset - ((s32) ((__INTPTR_TYPE__) object_ptr)))))) < 8)
      {
        offset = GT_LOAD_P(Vtable_00324768_object, object->ptr_0);
        label_1:
        GT_LOAD_FN(Vcall_00324768_2, GT_LOAD_P(Vtable_00324768_object, object->ptr_0)->ptr_c)(object);

        return 0;
      }
      object_ptr->u8_2 = (s8) (((u32) stride) >> 0x10);
      aux_ptr = ((void *) object_ptr) + 8;
      object_ptr->u8_3 = (s8) (((u32) stride) >> 0x18);
      object_ptr->u8_0 = (s8) stride;
      object_ptr->u8_1 = (s8) (((u32) stride) >> 8);
      offset = object->s32_70;
      object_ptr->u8_5 = (s8) (((u32) offset) >> 8);
      object_ptr->u8_6 = (s8) (((u32) offset) >> 0x10);
      object_ptr->u8_7 = (s8) (((u32) offset) >> 0x18);
      object_ptr->u8_4 = (s8) offset;
      status = (s8) object->u8_58;
      goto label_3;
    }
  }
  else
  {
    if (object->s32_8 != 2)
    {
      status = (s8) object->u8_58;
      goto label_3;
    }
    stride = FUN_00323e80(object->s32_9c, GT_LOAD_P(void, object->voidptr_68), object->s32_6c);
    object->s32_9c = stride;
    if (((s8) object->u8_58) != '\0')
    {
      if (((s32) ((gt_u32_from_ptr(temp_ptr) + (u32) (offset - ((s32) ((__INTPTR_TYPE__) object_ptr)))))) < 4)
      {
        offset = GT_LOAD_P(Vtable_00324768_object, object->ptr_0);
        goto label_1;
      }
      object_ptr->u8_0 = (s8) (((u32) stride) >> 0x18);
      object_ptr->u8_1 = (s8) (((u32) stride) >> 0x10);
      aux_ptr = &object_ptr->u8_4;
      offset = object->s32_9c;
      object_ptr->u8_2 = (s8) (((u32) offset) >> 8);
      object_ptr->u8_3 = (s8) offset;
      status = (s8) object->u8_58;
      goto label_3;
    }
  }
  status = '\0';
  label_3:
  if (status == '\0')
  {
    offset = object->s32_88;
  }
  else
  {
    GT_LOAD_FN(Vcall_00324768_2, GT_LOAD_P(Vtable_00324768_object, object->ptr_0)->ptr_c)(object);
    offset = object->s32_88;
  }

  object->u8_98 = 1;
  object->s32_94 = ((s32) ((__INTPTR_TYPE__) aux_ptr)) - offset;
  return 1;
}
