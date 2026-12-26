/* GT PSP EBOOT 0x00121d10 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00121d10(Arg0Object_86d33c *object)
{
  LocalView_p2r9g_b04_00_00121d10_tmp *object_ptr;
  u32 word;
  u32 value;
  u8 *aux_ptr;
  void *temp_ptr;
  if ((object->s32_4 + (object->s32_c * 0x268)) == 0)
  {
    return;
  }
  object->s32_14 = object->s32_10;
  object_ptr = (void *) FUN_00127b10((void *) ((__INTPTR_TYPE__) (object->s32_4 + (object->s32_c * 0x268))));
  value = GT_LOAD_FN(Vcall_00121d10_1, object_ptr->ptr_28);
  object->s32_10 = value;
  object->s32_18 = value & (~object->s32_14);
  aux_ptr = (void *) FUN_d37e_00127b10(object->s32_4 + (object->s32_c * 0x268));
  temp_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_001259c8(((void *) aux_ptr) + 0x2c)));
  GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
  aux_ptr = (void *) FUN_d37e_00127b10(object->s32_4 + (object->s32_c * 0x268));
  temp_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_001259d0(((void *) aux_ptr) + 0x2c)));
  GT_STORE_P(object->ptr_20 , (void *) temp_ptr);
  object->s32_28 = object->s32_24;
  object_ptr = (void *) FUN_d37e_00127b10(object->s32_4 + (object->s32_c * 0x268));
  value = object_ptr->u32_24;
  object->s32_2c = value & (~object->s32_28);
  object->s32_34 = object->s32_30;
  object->s32_24 = value;
  object->s32_30 = 0;
  if (object->s32_8 == 0)
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_18)(object, 1));
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    else
    {
      object->s32_30 = object->s32_30 | 1;
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_18)(object, 2));
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    else
    {
      object->s32_30 = object->s32_30 | 2;
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_18)(object, 0x20));
    value = object->s32_30;
    if (object_ptr != 0)
    {
      value = value | 4;
      object->s32_30 = value;
    }
    if ((value & 2) != 0)
    {
      word = object->s32_34;
      goto label_1;
    }
    if ((value & 4) != 0)
    {
      word = object->s32_34;
      goto label_1;
    }
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_18)(object, 4));
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    else
    {
      object->s32_30 = object->s32_30 | 8;
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_18)(object, 8));
    value = object->s32_30;
    if (object_ptr != 0)
    {
      value = value | 0x10;
      object->s32_30 = value;
    }
  }
  else
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_28)(object, 8));
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    else
    {
      object->s32_30 = object->s32_30 | 1;
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_1c)(object, 0x12));
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    else
    {
      object->s32_30 = object->s32_30 | 2;
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_28)(object, 10));
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    else
    {
      object->s32_30 = object->s32_30 | 0x20;
      object_ptr = (void *) GT_LOAD_P(Vtable_00121d10_object, object->ptr_0);
    }
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00121d10_1, GT_LOAD_P(Vtable_00121d10_object, object->ptr_0)->ptr_28)(object, 0xc));
    value = object->s32_30;
    if (object_ptr != 0)
    {
      value = value | 0x80;
      object->s32_30 = value;
    }
  }
  word = object->s32_34;
  label_1:
  object->s32_38 = value & (~word);

  return;
}
