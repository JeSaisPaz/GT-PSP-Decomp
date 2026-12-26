/* GT PSP EBOOT 0x003cc45c - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003cc45c(Arg0Object_a51285 *object, u32 value2, u32 value3, float fvalue4)
{
  s32 offset;
  LocalView_p2_b15_00_003cc45c_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_a0);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c13a0);
  if (object_ptr == 0)
  {
    label_1:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_98);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_1;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_98);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_98);
    }
  }
  if (object_ptr == 0)
  {
    label_2:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_8c);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_2;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_8c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_8c);
    }
  }
  if (object_ptr == 0)
  {
    label_3:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_84);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_3;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_84);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_84);
    }
  }
  if (object_ptr == 0)
  {
    label_4:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_2c);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
        goto label_4;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_2c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_2c);
    }
  }
  GT_STORE_P(object->ptr_0 , gen_tbl_004c13c0);
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_24);
      goto label_5;
    }
    GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0, 0.0f);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_24);
      goto label_5;
    }
    GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cc45c_ptr, object->ptr_24);
  label_5:
  if ((object_ptr != 0) && ((offset = object_ptr->s32_8, object_ptr->s32_8 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003cc45c_1, GT_LOAD_P(Vtable_003cc45c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
  }

  GT_STORE_P(object->ptr_0 , gen_tbl_004bf000);
  return;
}
