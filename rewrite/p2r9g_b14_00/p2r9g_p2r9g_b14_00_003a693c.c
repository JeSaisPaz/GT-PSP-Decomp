/* GT PSP EBOOT 0x003a693c - leaf helper */
#include "p2r9g_b14_00.h"
Arg3Object_7b657d *p2r9g_p2r9g_b14_00_003a693c(Arg3Object_7b657d *object, s32 *object2, s32 *object3, Arg3Object_7b657d *object4)
{
  u8 *cursor;
  u32 word;
  void *aux_ptr;
  LocalView_p2r9g_b14_00_003a693c_ptr2 *object_ptr;
  GenCode temp_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  void *call_ptr;
  word = object4->u32_10;
  cursor = (u8 *) ((__INTPTR_TYPE__) (*object2));
  call_ptr = (void *) ((__INTPTR_TYPE__) (*object3));
  result = object4->u32_8;
  out_value = object4->u32_4;
  call_result = object4->u32_0;
  temp_ptr = (void *) ((GenCode ) GT_LOAD_P(void, object4->voidptr_c));
  if (cursor != call_ptr)
  {
    do
    {
      object_ptr = (void *) ((((s32) word) >> 1) + cursor);
      aux_ptr = temp_ptr;
      if ((word & 1) != 0)
      {
        aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_0)))))));
      }
      ((FnPtr_003a693c_ptr_0) aux_ptr)(object_ptr, call_result, out_value, result);
      object_ptr = (void *) (cursor + 4);
      if (cursor == 0)
      {
        object_ptr = 0;
      }
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }
    while (cursor != call_ptr);
  }
  object->u32_8 = result;
  object->u32_4 = out_value;
  object->u32_0 = call_result;
  GT_STORE_P(object->ptr_c , (void *) temp_ptr);
  object->u32_10 = word;
  return object;
}
