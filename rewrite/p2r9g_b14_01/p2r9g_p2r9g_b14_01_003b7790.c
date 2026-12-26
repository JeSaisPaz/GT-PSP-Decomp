/* GT PSP EBOOT 0x003b7790 - leaf helper */
#include "p2r9g_b14_01.h"
u64 p2r9g_p2r9g_b14_01_003b7790(void *value, void *value2, Arg2Object_c07377 *object3)
{
  u64 word;
  void *aux_ptr;
  GenCode temp_ptr;
  u32 data_word;
  temp_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
  data_word = object3->u32_4;
  word = (((u64) data_word) << 32) | object3->u32_0;
  if (value != value2)
  {
    do
    {
      aux_ptr = temp_ptr;
      if ((data_word & 1) != 0)
      {
        aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((GenCode ) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) + (*((s32 *) (value + (((s32) data_word) >> 1)))))))));
      }
      ((FnPtr_003b7790_ptr_0) aux_ptr)(value + (((s32) data_word) >> 1));
      value = value + 4;
    }
    while (value2 != value);
  }
  return word;
}
