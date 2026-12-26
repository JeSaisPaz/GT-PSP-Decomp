/* GT PSP EBOOT 0x003ac860 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_003ac860(Arg0Object_467735 *object)
{
  Frame_003ac860 frame;
  s32 offset;
  u32 *aux_ptr;
  LocalView_p2_b14_00_003ac860_ptr2 *object_ptr;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_58)) + (-0xc));
  GT_STORE_P(object->ptr_0 , gen_tbl_004befc0);
  if (aux_ptr == gen_arru32_00571298)
  {
    label_1:
    object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_54);

  }
  else
  {
    offset = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_58)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      thunk_FUN_182d_00331254(aux_ptr, frame.slot_20);
      goto label_1;
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_54);
  }
  if (object_ptr == 0)
  {
    label_2:
    object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_4c);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_2;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_4c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_4c);
    }
  }
  if (object_ptr == 0)
  {
    label_3:
    object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_3c);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_3;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_3c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_3c);
    }
  }
  if (object_ptr == 0)
  {
    label_4:
    object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_2c);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_4;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_2c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_2c);
    }
  }
  GT_STORE_P(object->ptr_0 , gen_tbl_004befe0);
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_24);
      goto label_5;
    }
    GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_24);
      goto label_5;
    }
    GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003ac860_ptr2, object->ptr_24);
  label_5:
  if ((object_ptr != 0) && ((offset = object_ptr->s32_8, object_ptr->s32_8 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003ac860_1, GT_LOAD_P(Vtable_003ac860_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }

  GT_STORE_P(object->ptr_0 , gen_tbl_004bf000);
  FUN_00360654(object);
  return;
}
