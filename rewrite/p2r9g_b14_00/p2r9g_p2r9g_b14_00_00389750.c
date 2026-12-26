/* GT PSP EBOOT 0x00389750 - leaf helper */
#include "p2r9g_b14_00.h"
s32 p2r9g_p2r9g_b14_00_00389750(s32 *object, s32 value2, s32 value3, s32 value4)
{
  void *aux_ptr;
  u8 *cursor;
  void *temp_ptr;
  cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
  temp_ptr = cursor + (*((u32 *) (cursor + (-0xc))));
  if (((u32) (value3 + value4)) <= (*((u32 *) (cursor + (-0xc)))))
  {
    aux_ptr = (void *) FUN_003895d8(cursor + value3, temp_ptr, value2, value4 + value2, gen_code_003895c4);
    if (temp_ptr != aux_ptr)
    {
      return ((u8 *) aux_ptr) - cursor;
    }
    if (value4 == 0)
    {
      return ((u8 *) aux_ptr) - cursor;
    }
  }
  return -1;
}
