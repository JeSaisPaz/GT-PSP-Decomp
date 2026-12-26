/* GT PSP EBOOT 0x002de160 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002de160(void)
{
  s32 offset;
  LocalView_p2r9g_b11_00_002de160_ptr *object_ptr;
  s32 buffer[4];
  u8 *buffer_bytes = (u8 *) buffer;
  FUN_002e7808();
  offset = (s32) ((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) buffer_bytes);
  object_ptr = (LocalView_p2r9g_b11_00_002de160_ptr *) (buffer_bytes + offset);
  offset = FUN_656a_002da268(buffer_bytes + offset);
  FUN_002e782c();
  if (0 < offset)
  {
    do
    {
      offset = offset + (-1);
      FUN_002d4d54((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + 0x3c), 4);
      object_ptr = ((void *) object_ptr) + 4;
    }
    while (offset != 0);
  }
  return;
}
