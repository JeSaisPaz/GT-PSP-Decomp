/* GT PSP EBOOT 0x003a656c - leaf helper */
#include "p2r9g_b14_00.h"
u64 p2r9g_p2r9g_b14_00_003a656c(s32 *object, s32 *object2, Arg2Object_c07377 *object3)
{
  u64 word;
  u8 *cursor;
  u8 *this_ptr;
  s32 *aux_ptr;
  void *temp_ptr;
  GenCode call_ptr;
  void *data_ptr;
  u32 value;
  cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
  data_ptr = (void *) ((__INTPTR_TYPE__) (*object2));
  call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
  value = object3->u32_4;
  word = (((u64) value) << 32) | object3->u32_0;
  if (cursor != data_ptr)
  {
    do
    {
      temp_ptr = call_ptr;
      this_ptr = cursor + (((s32) value) >> 1);
      if ((value & 1) != 0)
      {
        temp_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) + (*((s32 *) this_ptr))))));
      }
      ((void (*)(void *)) ((__INTPTR_TYPE__) temp_ptr))(this_ptr);
      aux_ptr = (void *) (cursor + 4);
      if (cursor == 0)
      {
        aux_ptr = 0;
      }
      cursor = (u8 *) ((__INTPTR_TYPE__) (*aux_ptr));
    }
    while (cursor != data_ptr);
  }
  return word;
}
