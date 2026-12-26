/* GT PSP EBOOT 0x003bd058 - leaf helper */
#include "g2x_extra.h"
u32 gen_g2x_extra_003bd058(Arg0Object_bbebad *object)
{
  s32 offset;
  LocalView_g2x_extra_003bd058_ptr *object_ptr;
  u32 *aux_ptr;
  u32 *cursor;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c0280);
  GT_STORE_P(object->ptr_8 , (void *) gen_tbl_004c02d0);
  GT_STORE_P(object->ptr_c , (void *) gen_tbl_004c02e4);
  cursor = ((void *) object) + 0x28;
  if (((void *) object) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff0)))
  {
    while (aux_ptr = (u32 *) (((u8 *) cursor) + (-8)), ((void *) cursor) != (((void *) object) + 0x10))
    {
      object_ptr = (LocalView_g2x_extra_003bd058_ptr *) ((__INTPTR_TYPE__) cursor[-1]);
      cursor = aux_ptr;
      if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(Vcall_003bd058_1, GT_LOAD_P(Vtable_003bd058_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_003bd058_1, GT_LOAD_P(Vtable_003bd058_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
    }

  }
  GT_STORE_P(object->ptr_c , (void *) gen_tbl_004bb560);
  GT_STORE_P(object->ptr_8 , (void *) gen_tbl_004bb548);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb518);
  return FUN_00360654(object);
}
