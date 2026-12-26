/* GT PSP EBOOT 0x0041889c - leaf helper */
#include "p2r9g_b16_00.h"
s32 p2r9g_p2r9g_b16_00_0041889c(s32 *object, s8 value2, u32 value3)
{
  void *aux_ptr;
  u8 *cursor;
  cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
  if (value3 < (*((u32 *) (cursor + (-0xc)))))
  {
    aux_ptr = (void *) FUN_00375998(cursor + value3, (s32) value2, (*((u32 *) (cursor + (-0xc)))) - value3);
    if (aux_ptr != 0)
    {
      return ((u8 *) aux_ptr) - cursor;
    }
  }
  return -1;
}
