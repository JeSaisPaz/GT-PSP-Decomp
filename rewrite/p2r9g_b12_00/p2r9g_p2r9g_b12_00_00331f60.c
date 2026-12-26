/* GT PSP EBOOT 0x00331f60 - leaf helper */
#include "p2r9g_b12_00.h"
s32 p2r9g_p2r9g_b12_00_00331f60(u32 *object)
{
  s32 offset;
  u32 word;
  u32 *aux_ptr;
  aux_ptr = (u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object)) & 0xfffffffc));
  word = *aux_ptr;
  if (object != aux_ptr)
  {
    word = word | (~((-1) << ((((u32) ((__UINTPTR_TYPE__) object)) & 3) << 3)));
  }
  offset = ((u8 *) aux_ptr) - ((u8 *) object);
  while (1)
  {
    if ((word & 0xff) == 0)
    {
      return offset;
    }
    if (((word & 0xffff) >> 8) == 0)
    {
      return offset + 1;
    }
    if (((word & 0xffffff) >> 0x10) == 0)
    {
      return offset + 2;
    }
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    if ((word >> 0x18) == 0)
      break;
    word = *aux_ptr;
    offset = offset + 4;
  }

  return offset + 3;
}
