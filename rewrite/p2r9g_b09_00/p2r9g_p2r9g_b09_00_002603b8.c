/* GT PSP EBOOT 0x002603b8 - leaf helper */
#include "p2r9g_b09_00.h"
u32 p2r9g_p2r9g_b09_00_002603b8(Arg0Object_e9849c *value, void *value2, u32 value3)
{
  u8 *cursor;
  s32 state;
  LocalView_p2r9g_b09_00_002603b8_ptr *object_ptr;
  cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_002603b8_1, GT_LOAD_P(Vtable_002603b8_obj1, ((LocalView_p2r9g_b09_00_002603b8_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (GT_LOAD_P(void, value->voidptr_28) + (-4))))))->ptr_0)->ptr_8)(((LocalView_p2r9g_b09_00_002603b8_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (GT_LOAD_P(void, value->voidptr_28) + (-4)))))), value2, gt_ptr_from_u32(value3)));
  if (cursor == ((void *) ((__INTPTR_TYPE__) 2)))
  {
    cursor = (void *) GT_LOAD_P(void, value->voidptr_28);
  }
  else
  {
    cursor = (void *) GT_LOAD_P(void, value->voidptr_28);
    do
    {
      object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-4)))));
      GT_LOAD_FN(Vcall_002603b8_2, GT_LOAD_P(Vtable_002603b8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, value);
      GT_LOAD_FN(Vcall_002603b8_3, GT_LOAD_P(Vtable_002603b8_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
      cursor = GT_LOAD_P(void, value->voidptr_28) + (-4);
      GT_STORE_P(value->ptr_28 , (void *) cursor);
      if (((u32) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) cursor)) - value->s32_24)) >> 2)))) <= value3)
      {
        return 1;
      }
      state = GT_LOAD_FN(Vcall_002603b8_1, GT_LOAD_P(Vtable_002603b8_obj1, ((LocalView_p2r9g_b09_00_002603b8_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (GT_LOAD_P(void, value->voidptr_28) + (-4))))))->ptr_0)->ptr_8)(((LocalView_p2r9g_b09_00_002603b8_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (GT_LOAD_P(void, value->voidptr_28) + (-4)))))), 0, 0);
      cursor = (void *) GT_LOAD_P(void, value->voidptr_28);
    }
    while (state != 2);
  }
  object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-4)))));
  GT_LOAD_FN(Vcall_002603b8_2, GT_LOAD_P(Vtable_002603b8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, value);
  GT_LOAD_FN(Vcall_002603b8_3, GT_LOAD_P(Vtable_002603b8_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
  GT_STORE_P(value->ptr_28 , (void *) (GT_LOAD_P(void, value->voidptr_28) + (-4)));
  value->s32_38 = value->s32_38 + 8;
  FUN_0025d584(value, value2);
  return 0;
}
