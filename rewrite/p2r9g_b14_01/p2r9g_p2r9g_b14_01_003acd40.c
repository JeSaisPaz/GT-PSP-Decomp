/* GT PSP EBOOT 0x003acd40 - leaf helper */
#include "p2r9g_b14_01.h"
u64 p2r9g_p2r9g_b14_01_003acd40(void *value, void *value2, Arg2Object_c07377 *object3)
{
  u64 word;
  void *aux_ptr;
  s32 *temp_ptr;
  LocalView_p2r9g_b14_01_003acd40_ptr3 *object_ptr;
  GenCode call_ptr;
  s32 offset;
  u32 data_word;
  call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
  data_word = object3->u32_4;
  word = (((u64) data_word) << 0x20) | object3->u32_0;
  if (value != value2)
  {
    offset = ((s32) data_word) >> 1;
    object_ptr = value + offset;
    do
    {
      temp_ptr = value + offset;
      value = value + 0x400;
      aux_ptr = call_ptr;
      if ((data_word & 1) != 0)
      {
        aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_0)))))));
        temp_ptr = (void *) object_ptr;
      }
      object_ptr = ((void *) object_ptr) + 0x400;
      ((FnPtr_003acd40_ptr_0) aux_ptr)(temp_ptr);
    }
    while (value2 != value);
  }
  return word;
}
