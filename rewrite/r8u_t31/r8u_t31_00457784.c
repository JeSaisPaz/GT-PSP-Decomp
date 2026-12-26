/* GT PSP EBOOT 0x00457784 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_00457784(u8 *object, u32 value2, s32 value3, u32 value4)
{
  u32 offset;
  s32 offset2;
  u8 *handle;
  offset = value4 & 0x4a;
  if ((offset != 0x40) && (offset != 8))
  {
    handle = object;
    do
    {
      handle = R8U_P(R8U_A((void *) handle) + (-1));
      offset = value2 / 10;
      *handle = *((u8 *) R8U_P(R8U_P((value3 + GenSrem(value2, 10)) + 4)));
      value2 = offset;
    }
    while (offset != 0);
    return ((s32) R8U_A(object)) - ((s32) R8U_A(handle));
  }
  if (offset == 0x40)
  {
    handle = object;
    do
    {
      offset = value2 & 7;
      handle = R8U_P(R8U_A((void *) handle) + (-1));
      value2 = value2 >> 3;
      *handle = *((u8 *) R8U_P(R8U_P((value3 + offset) + 4)));
    }
    while (value2 != 0);
    return ((s32) R8U_A(object)) - ((s32) R8U_A(handle));
  }
  offset2 = 0x14;
  if ((value4 & 0x4000) == 0)
  {
    offset2 = 4;
  }
  handle = object;
  do
  {
    offset = value2 & 0xf;
    handle = R8U_P(R8U_A((void *) handle) + (-1));
    value2 = value2 >> 4;
    *handle = *((u8 *) R8U_P(R8U_P((offset2 + value3) + offset)));
  }
  while (value2 != 0);
  return ((s32) R8U_A(object)) - ((s32) R8U_A(handle));
}
