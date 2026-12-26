/* GT PSP EBOOT 0x003d59b4 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003d59b4(Arg0Object_93cfe2 *object, u32 value2, u32 value3)
{
  Frame_003d59b4 frame;
  s32 state;
  u8 *cursor;
  LocalView_p2_b15_00_003d59b4_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_148);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1608);
  if (object_ptr == 0)
  {
    label_1:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_140);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
        goto label_1;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_140);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_140);
    }
  }
  if (object_ptr == 0)
  {
    label_2:
    cursor = GT_LOAD_P(void, object->voidptr_54);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
        goto label_2;
      }
      cursor = GT_LOAD_P(void, object->voidptr_54);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_54);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00571298)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_50);
  }
  else
  {
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      thunk_FUN_00331254(cursor + (-0xc), frame.slot_20);
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_50);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_50);
    }
  }
  if (object_ptr == 0)
  {
    label_3:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_48);

  }
  else
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
        goto label_3;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_48);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_48);
    }
  }
  if (object_ptr != 0)
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_3c);
      goto label_4;
    }
    GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0);
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_3c);
      goto label_4;
    }
    GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d59b4_ptr, object->ptr_3c);
  label_4:
  if ((object_ptr != 0) && ((cursor = GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0);
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003d59b4_1, GT_LOAD_P(Vtable_003d59b4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
    }
  }

  FUN_003d3388(object);
  FUN_00360654(object);
  return;
}
