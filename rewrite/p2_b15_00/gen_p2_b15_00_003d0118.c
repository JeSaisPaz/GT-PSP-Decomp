/* GT PSP EBOOT 0x003d0118 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003d0118(Arg0Object_52b6ba *object, u32 value2, u32 value3)
{
  s32 offset;
  LocalView_p2_b15_00_003d0118_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d0118_ptr, object->ptr_84);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1530);
  if (object_ptr == 0)
  {
    label_1:
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d0118_ptr, object->ptr_2c);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003d0118_1, GT_LOAD_P(Vtable_003d0118_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003d0118_1, GT_LOAD_P(Vtable_003d0118_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
        goto label_1;
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d0118_ptr, object->ptr_2c);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d0118_ptr, object->ptr_2c);
    }
  }
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1550);
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d0118_ptr, object->ptr_24);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_003d0118_1, GT_LOAD_P(Vtable_003d0118_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0, 0);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d0118_ptr, object->ptr_24);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_003d0118_1, GT_LOAD_P(Vtable_003d0118_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d0118_ptr, object->ptr_24);
  label_2:
  if ((object_ptr != 0) && ((offset = object_ptr->s32_8, object_ptr->s32_8 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003d0118_1, GT_LOAD_P(Vtable_003d0118_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
  }

  GT_STORE_P(object->ptr_0 , gen_tbl_004bf000);
  FUN_00360654(object);
  return;
}
