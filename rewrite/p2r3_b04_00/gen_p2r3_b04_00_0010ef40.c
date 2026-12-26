/* GT PSP EBOOT 0x0010ef40 - leaf helper */
#include "p2r3_b04_00.h"
u32 gen_p2r3_b04_00_0010ef40(Arg0Object_c1c327 *value)
{
  s32 offset;
  s32 delta;
  LocalView_p2r3_b04_00_0010ef40_ptr *object_ptr;
  LocalView_p2r3_b04_00_0010ef40_ptr2 *item_ptr;
  FUN_003304e0(value);
  if (value->u8_28 == '\0')
    goto label_1;
  object_ptr = (void *) GT_LOAD_P(void, value->voidptr_d8);
  value->u8_28 = 0;
  value->u32_d4 = 0;
  value->u32_d8 = 0;
  if (object_ptr == 0)
  {
    label_2:
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_e0);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_2;
      }
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_e0);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_e0);
    }
  }
  value->u32_dc = 0;
  value->u32_e0 = 0;
  if (object_ptr == 0)
  {
    label_3:
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_e8);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_3;
      }
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_e8);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_e8);
    }
  }
  value->u32_e4 = 0;
  value->u32_e8 = 0;
  if (object_ptr == 0)
  {
    label_4:
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_f0);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_4;
      }
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_f0);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_f0);
    }
  }
  value->u32_ec = 0;
  value->u32_f0 = 0;
  if (object_ptr == 0)
  {
    label_5:
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_f8);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_5;
      }
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_f8);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_f8);
    }
  }
  value->u32_f4 = 0;
  value->u32_f8 = 0;
  if (object_ptr == 0)
  {
    label_6:
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_100);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_6;
      }
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_100);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_100);
    }
  }
  value->u32_fc = 0;
  value->u32_100 = 0;
  if (object_ptr == 0)
  {
    label_7:
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_108);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_7;
      }
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_108);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_108);
    }
  }
  value->u32_104 = 0;
  value->u32_108 = 0;
  if (object_ptr == 0)
  {
    label_8:
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_110);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_8;
      }
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_110);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_110);
    }
  }
  value->u32_10c = 0;
  value->u32_110 = 0;
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  offset = 0;
  item_ptr = ((void *) value) + 0x800;
  do
  {
    object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_34);
    item_ptr->u32_30 = 0;
    item_ptr->u32_34 = 0;
    if (object_ptr == 0)
    {
      label_9:
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);

    }
    else
    {
      delta = object_ptr->s32_4;
      object_ptr->s32_4 = delta + (-1);
      if (delta == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        delta = object_ptr->s32_8;
        object_ptr->s32_8 = delta + (-1);
        if (delta == 1)
        {
          GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_9;
        }
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
      }
    }
    item_ptr->u32_0 = 0;
    item_ptr->u32_4 = 0;
    item_ptr->u32_8 = 0;
    item_ptr->u32_c = 0;
    if (object_ptr == 0)
    {
      label_10:
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_1c);

    }
    else
    {
      delta = object_ptr->s32_4;
      object_ptr->s32_4 = delta + (-1);
      if (delta == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        delta = object_ptr->s32_8;
        object_ptr->s32_8 = delta + (-1);
        if (delta == 1)
        {
          GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_10;
        }
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_1c);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_1c);
      }
    }
    item_ptr->u32_10 = 0;
    item_ptr->u32_14 = 0;
    item_ptr->u32_18 = 0;
    item_ptr->u32_1c = 0;
    if (object_ptr == 0)
    {
      label_11:
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_2c);

    }
    else
    {
      delta = object_ptr->s32_4;
      object_ptr->s32_4 = delta + (-1);
      if (delta == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        delta = object_ptr->s32_8;
        object_ptr->s32_8 = delta + (-1);
        if (delta == 1)
        {
          GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_11;
        }
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_2c);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_2c);
      }
    }
    item_ptr->u32_20 = 0;
    item_ptr->u32_24 = 0;
    item_ptr->u32_28 = 0;
    item_ptr->u32_2c = 0;
    if ((object_ptr != 0) && ((delta = object_ptr->s32_4, object_ptr->s32_4 = delta + (-1), delta == 1)))
    {
      GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      delta = object_ptr->s32_8;
      object_ptr->s32_8 = delta + (-1);
      if (delta == 1)
      {
        GT_LOAD_FN(Vcall_0010ef40_1, GT_LOAD_P(Vtable_0010ef40_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      }
    }
    offset = offset + 1;
    item_ptr = ((void *) item_ptr) + 0x40;
  }
  while (offset != 4);
  label_1:
  return FUN_73c9_0033057c(value);
}
