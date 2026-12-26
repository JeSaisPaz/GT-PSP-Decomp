/* GT PSP EBOOT 0x003acff0 - leaf helper */
#include "stubs_real.h"
Arg3Object_9603de *gen_real_003acff0(Arg3Object_9603de *object, void *value2, void *value3, Arg3Object_9603de *object4)
{
  void *aux_ptr;
  s32 *temp_ptr;
  LocalView_real_003acff0_ptr3 *object_ptr;
  GenCode call_ptr;
  u32 result;
  u32 word;
  result = object4->u32_8;
  call_ptr = (void *) ((GenCode ) GT_LOAD_P(void, object4->voidptr_0));
  word = object4->u32_4;
  if (value2 != value3)
  {
    object_ptr = value2 + (((s32) word) >> 1);
    do
    {
      temp_ptr = value2 + (((s32) word) >> 1);
      value2 = value2 + 0x400;
      aux_ptr = call_ptr;
      if ((word & 1) != 0)
      {
        aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_0)))))));
        temp_ptr = (void *) object_ptr;
      }
      object_ptr = ((void *) object_ptr) + 0x400;
      ((FnPtr_003acff0_ptr_0) aux_ptr)(temp_ptr, result);
    }
    while (value3 != value2);
  }
  GT_STORE_P(object->ptr_0 , (void *) call_ptr);
  object->u32_4 = word;
  object->u32_8 = result;
  return object;
}
