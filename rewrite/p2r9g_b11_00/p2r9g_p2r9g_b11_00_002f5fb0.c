/* GT PSP EBOOT 0x002f5fb0 - leaf helper */
#include "p2r9g_b11_00.h"
s64 p2r9g_p2r9g_b11_00_002f5fb0(Arg0Object_315c50 *value, u32 value2, u32 value3, u32 value4)
{
  s32 state;
  void *aux_ptr;
  u8 word;
  LocalView_p2r9g_b11_00_002f5fb0_tmp3 *object_ptr;
  u64 result;
  (void) value2;
  word = 0;
  if (value->s32_34 != 0)
  {
    result = FUN_002f5df0(value, value2);
    aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (((u64) result) >> 0x20)));
    object_ptr = (LocalView_p2r9g_b11_00_002f5fb0_tmp3 *) ((__INTPTR_TYPE__) ((s32) result));
    word = 0;
    if (object_ptr != aux_ptr)
    {
      word = 0;
      do
      {
        state = FUN_002f5e88(value, object_ptr->u32_4, value3, value4);
        object_ptr = ((void *) object_ptr) + 8;
        word = word || (state != 0);
      }
      while (object_ptr != aux_ptr);
    }
  }
  return word;
}
