/* GT PSP EBOOT 0x0009d1f8 - leaf helper */
#include "p2r6_b02_00.h"
void p2r6_p2r6_b02_00_0009d1f8(Arg0Object_41fbab *object)
{
  u32 *aux_ptr;
  u32 *cursor;
  u32 *temp_ptr;
  LocalView_p2r6_b02_00_0009d1f8_ptr4 *object_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004be7e8);
  if (object->u32_c != 0)
  {
    thunk_FUN_00360654(object->u32_c);
  }
  if (GT_LOAD_P(void, object->voidptr_8) == 0)
  {
    cursor = GT_LOAD_P(void, object->voidptr_4);
  }
  else
  {
    GT_LOAD_FN(Vcall_0009d1f8_1, GT_LOAD_P(Vtable_0009d1f8_obj1, ((LocalView_p2r6_b02_00_0009d1f8_obj1 *) GT_LOAD_P(void, object->voidptr_8))->ptr_0)->ptr_4)(((LocalView_p2r6_b02_00_0009d1f8_obj1 *) GT_LOAD_P(void, object->voidptr_8)), GT_LOAD_P(void, object->voidptr_4));
    cursor = GT_LOAD_P(void, object->voidptr_4);
  }
  if (cursor != 0)
  {
    temp_ptr = (u32 *) (((u8 *) cursor) + ((cursor[-1] * 0x1f) * 4));
    object_ptr = (LocalView_p2r6_b02_00_0009d1f8_ptr4 *) (((u8 *) temp_ptr) + (-124));
    aux_ptr = (void *) object_ptr;
    if (cursor != temp_ptr)
    {
      do
      {
        temp_ptr = aux_ptr;
        (void) cursor;
        object_ptr = ((void *) object_ptr) + (-124);
        GT_LOAD_FN(Vcall_0009d1f8_2, GT_LOAD_P(Vtable_0009d1f8_ptr4, *(GT_PTR32(Vtable_0009d1f8_ptr4) *) temp_ptr)->ptr_0)(temp_ptr);
        aux_ptr = (u32 *) (((u8 *) temp_ptr) + (-124));
      }
      while (GT_LOAD_P(void, object->voidptr_4) != temp_ptr);
    }
    thunk_FUN_1eba_0035dfc0((u32 *) (((u8 *) temp_ptr) + (-4)));
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004be990);
  FUN_00360654(object);
  return;
}
