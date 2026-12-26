/* GT PSP EBOOT 0x003416d0 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_003416d0(Arg0Object_34d90e *object, Arg1Object_02037b *value2)
{
  LocalView_p2_b13_00_003416d0_ptr *object_ptr;
  s32 state;
  void *aux_ptr;
  s32 status;
  void *temp_ptr;
  LocalView_p2_b13_00_003416d0_ptr2 *item_ptr;
  item_ptr = GT_LOAD_P(LocalView_p2_b13_00_003416d0_ptr2, value2->ptr_10);
  object_ptr = FUN_00343b28(item_ptr, 0);
  if (((u8) object_ptr->s8_0) == '\0')
  {
    status = item_ptr->s32_14;
  }
  else
  {
    status = object_ptr->s32_4;
    if (status == (-1))
    {
      status = item_ptr->s32_14;
    }
    else
    {
      state = GT_LOAD_FN(Vcall_003416d0_1, GT_LOAD_P(Vtable_003416d0_object, object->ptr_0)->ptr_90)(object);
      if (status != state)
      {
        status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
        goto label_1;
      }
      status = item_ptr->s32_14;
    }
  }
  if (status == 0x2714)
  {
    temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
    aux_ptr = FUN_00343b28(item_ptr, 0);
    FUN_0033cb7c(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
    status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
  }
  else
    if (status < 0x2715)
  {
    if (status == 7)
    {
      temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
      aux_ptr = FUN_00343b28(item_ptr, 0);
      FUN_0033d73c(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0, 0, item_ptr->u32_8, item_ptr->u32_c);
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
    }
    else
    {
      if (status < 8)
      {
        if (status == 3)
        {
          temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
          aux_ptr = FUN_00343b28(item_ptr, 0);
          FUN_0033ffc8(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0, 0, item_ptr->u32_8, item_ptr->u32_c);
          status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          goto label_1;
        }
        if (status < 4)
        {
          if (status == 1)
          {
            temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
            aux_ptr = FUN_00343b28(item_ptr, 0);
            FUN_0033d35c(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0, 0, item_ptr->u32_8, item_ptr->u32_c);
            status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          }
          else
            if (status == 2)
          {
            temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
            aux_ptr = FUN_00343b28(item_ptr, 0);
            FUN_0033e850(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0, 0, item_ptr->u32_8, item_ptr->u32_c);
            status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          }
          else
          {
            status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          }
          goto label_1;
        }
        if (status == 5)
        {
          temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
          aux_ptr = FUN_00343b28(item_ptr, 0);
          FUN_0033e57c(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
          status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          goto label_1;
        }
        if (status < 6)
        {
          temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
          aux_ptr = FUN_00343b28(item_ptr, 0);
          FUN_0033cd30(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
          status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          goto label_1;
        }
      }
      else
      {
        if (status == 10)
        {
          temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
          aux_ptr = FUN_00343b28(item_ptr, 0);
          FUN_0033f41c(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0, 0, item_ptr->u32_8, item_ptr->u32_c);
          status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          goto label_1;
        }
        if (status < 0xb)
        {
          if (status == 8)
          {
            temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
            aux_ptr = FUN_00343b28(item_ptr, 0);
            FUN_00340e64(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0, 0, item_ptr->u32_8, item_ptr->u32_c);
            status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          }
          else
            if (status == 9)
          {
            temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
            aux_ptr = FUN_00343b28(item_ptr, 0);
            FUN_0033f4d0(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
            status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          }
          else
          {
            status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          }
          goto label_1;
        }
        if (status == 0x2712)
        {
          temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
          aux_ptr = FUN_00343b28(item_ptr, 0);
          FUN_0033d3f0(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0, 0, item_ptr->u32_8, item_ptr->u32_c);
          status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          goto label_1;
        }
        if (0x2712 < status)
        {
          temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
          aux_ptr = FUN_00343b28(item_ptr, 0);
          FUN_0033cc48(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
          status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          goto label_1;
        }
        if (status != 0x2711)
        {
          status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
          goto label_1;
        }
      }
      FUN_70d5_00343b28(item_ptr, 0);
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
    }
  }
  else
    if (status == 0x4e26)
  {
    temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
    aux_ptr = FUN_00343b28(item_ptr, 0);
    FUN_0033d320(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
    status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
  }
  else
    if (status < 0x4e27)
  {
    if (status == 0x4e22)
    {
      temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
      aux_ptr = FUN_00343b28(item_ptr, 0);
      FUN_0033cc18(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
    }
    else
      if (status < 0x4e23)
    {
      if (status == 0x2715)
      {
        temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
        aux_ptr = FUN_00343b28(item_ptr, 0);
        FUN_0033f6dc(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
        status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
      }
      else
        if (status == 0x4e21)
      {
        temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
        aux_ptr = FUN_00343b28(item_ptr, 0);
        FUN_003401c4(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0, 0, item_ptr->u32_8, item_ptr->u32_c);
        status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
      }
      else
      {
        status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
      }
    }
    else
      if (status == 0x4e24)
    {
      temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
      aux_ptr = FUN_00343b28(item_ptr, 0);
      FUN_00340c10(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
    }
    else
    {
      aux_ptr = GT_LOAD_P(void, value2->voidptr_c);
      if (status < 0x4e25)
      {
        temp_ptr = FUN_00343b28(item_ptr, 0);
        FUN_0033cd54(object, value2, aux_ptr, temp_ptr, item_ptr->u16_0);
        status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
      }
      else
      {
        temp_ptr = FUN_00343b28(item_ptr, 0);
        FUN_0033e060(object, value2, aux_ptr, temp_ptr, item_ptr->u16_0);
        status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
      }
    }
  }
  else
    if (status == 0x4e29)
  {
    temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
    aux_ptr = FUN_00343b28(item_ptr, 0);
    FUN_0033d834(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
    status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
  }
  else
    if (status < 0x4e2a)
  {
    if (status == 0x4e27)
    {
      temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
      aux_ptr = FUN_00343b28(item_ptr, 0);
      FUN_003412ec(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
    }
    else
      if (status == 0x4e28)
    {
      temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
      aux_ptr = FUN_00343b28(item_ptr, 0);
      FUN_0033e100(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
    }
    else
    {
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
    }
  }
  else
    if (status == 0x4e2b)
  {
    temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
    aux_ptr = FUN_00343b28(item_ptr, 0);
    FUN_0033cbe0(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
    status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
  }
  else
    if (status < 0x4e2b)
  {
    temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
    aux_ptr = FUN_00343b28(item_ptr, 0);
    FUN_0033d6b0(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
    status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
  }
  else
    if (status == 0x4e2c)
  {
    temp_ptr = GT_LOAD_P(void, value2->voidptr_c);
    aux_ptr = FUN_00343b28(item_ptr, 0);
    FUN_0033cba8(object, value2, temp_ptr, aux_ptr, item_ptr->u16_0);
    status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
  }
  else
  {
    status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003416d0_object, object->ptr_0);
  }
  label_1:
  status = GT_LOAD_FN(Vcall_003416d0_1, GT_LOAD_P(Vtable_003416d0_object, object->ptr_0)->ptr_a0)(object);

  if ((status == 0) || (((u8) object_ptr->s8_0) == '\0'))
  {
    return;
  }
  object_ptr->s8_0 = '\0';
  if (object_ptr->s32_4 == (-1))
  {
    FUN_74a4_0033ea90(object, item_ptr->u32_14, object_ptr, item_ptr->u16_0, 0, 1, item_ptr->u32_8, item_ptr->u32_c);
    return;
  }
  FUN_b77d_0033d1d4(object, object_ptr->s32_4, item_ptr->u32_14, object_ptr, item_ptr->u16_0, 1);
  return;
}
