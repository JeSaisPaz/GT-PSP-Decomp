/* GT PSP EBOOT 0x003de07c - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003de07c(Arg0Object_5b48e5 *object, u32 value2, u32 value3, float fvalue4)
{
  Frame_003de07c frame;
  s32 state;
  u8 *cursor;
  LocalView_p2_b15_00_003de07c_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_84);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2868);
  if (object_ptr == 0)
  {
    label_1:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_7c);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_1;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_7c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_7c);
    }
  }
  if (object_ptr == 0)
  {
    label_2:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_74);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_2;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_74);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_74);
    }
  }
  if (object_ptr == 0)
  {
    label_3:
    cursor = GT_LOAD_P(void, object->voidptr_50);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_3;
      }
      cursor = GT_LOAD_P(void, object->voidptr_50);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_50);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00571298)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_4c);
  }
  else
  {
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      thunk_FUN_00331254(cursor + (-0xc), frame.slot_20);
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_4c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_4c);
    }
  }
  if (object_ptr == 0)
  {
    label_4:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_44);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_4;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_44);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_44);
    }
  }
  if (object_ptr == 0)
  {
    label_5:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_3c);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_5;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_3c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_3c);
    }
  }
  if (object_ptr == 0)
  {
    label_6:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_2c);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_6;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_2c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_2c);
    }
  }
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2888);
  if (object_ptr != 0)
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_24);
      goto label_7;
    }
    GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_24);
      goto label_7;
    }
    GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003de07c_ptr, object->ptr_24);
  label_7:
  if ((object_ptr != 0) && ((cursor = GT_LOAD_P(void, object_ptr->voidptr_8), GT_STORE_P(object_ptr->ptr_8 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003de07c_1, GT_LOAD_P(Vtable_003de07c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
  }

  GT_STORE_P(object->ptr_0 , gen_tbl_004bf000);
  return;
}
