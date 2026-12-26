/* GT PSP EBOOT 0x000fa6bc - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000fa6bc(Arg0Object_8806a7 *object)
{
  s32 state;
  LocalView_p2_b03_00_000fa6bc_tmp2 *object_ptr;
  LocalView_p2_b03_00_000fa6bc_ptr *item_ptr;
  FUN_003304e0(((void *) object) + 0x10);
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
  object->u8_9 = 0;
  object->u8_8 = 0;
  object->u8_c = 0;
  if (object_ptr->s32_28 == 0)
  {
    state = object_ptr->s32_20;
  }
  else
  {
    item_ptr = GT_LOAD_P(void, object_ptr->voidptr_2c);
    object_ptr->u32_28 = 0;
    object_ptr->u32_2c = 0;
    if (item_ptr == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1));
      if (object_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , ((void *) object_ptr) + (-1));
        if (object_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
          object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
        }
        else
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
        }
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
      }
    }
    state = object_ptr->s32_20;
  }
  if (state == 0)
  {
    state = object_ptr->s32_8;
  }
  else
  {
    item_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
    object_ptr->u32_20 = 0;
    object_ptr->u32_24 = 0;
    if (item_ptr == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1));
      if (object_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , ((void *) object_ptr) + (-1));
        if (object_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
          object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
        }
        else
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
        }
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
      }
    }
    state = object_ptr->s32_8;
  }
  if (state == 0)
  {
    state = object_ptr->s32_34;
  }
  else
  {
    item_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
    object_ptr->u32_8 = 0;
    object_ptr->u32_c = 0;
    if (item_ptr == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1));
      if (object_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , (LocalView_p2_b03_00_000fa6bc_tmp2 *) (((u8 *) object_ptr) + (-1)));
        if (object_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
          object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
        }
        else
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
        }
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
      }
    }
    state = object_ptr->s32_34;
  }
  if (state == 0)
  {
    item_ptr = GT_LOAD_P(void, object_ptr->voidptr_40);
  }
  else
  {
    item_ptr = GT_LOAD_P(void, object_ptr->voidptr_38);
    object_ptr->u32_34 = 0;
    object_ptr->u32_38 = 0;
    if (item_ptr == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , (LocalView_p2_b03_00_000fa6bc_tmp2 *) (((u8 *) object_ptr) + (-1)));
      if (object_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , (LocalView_p2_b03_00_000fa6bc_tmp2 *) (((u8 *) object_ptr) + (-1)));
        if (object_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
          object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
        }
        else
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
        }
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, object->ptr_0);
      }
    }
    item_ptr = GT_LOAD_P(void, object_ptr->voidptr_40);
  }
  object_ptr->u32_3c = 0;
  object_ptr->u32_40 = 0;
  if ((item_ptr != 0) && ((object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_4), GT_STORE_P(item_ptr->ptr_4 , (LocalView_p2_b03_00_000fa6bc_tmp2 *) (((u8 *) object_ptr) + (-1))), object_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa6bc_tmp2, item_ptr->ptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (LocalView_p2_b03_00_000fa6bc_tmp2 *) (((u8 *) object_ptr) + (-1)));
    if (object_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_000fa6bc_1, GT_LOAD_P(Vtable_000fa6bc_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  FUN_0033057c((Arg0Object_8806a7 *) (((u8 *) object) + 16));
  return;
}
