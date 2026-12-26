/* GT PSP EBOOT 0x00457850 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_00457850(u8 *object, u32 value2, u32 value3, u32 value4, s32 value5, u32 value6)
{
  s32 offset;
  u32 offset2;
  u32 result;
  u8 *handle;
  s64 state;
  (void) value2;
  state = (((u64) value4) << 32) | ((u32) value3);
  offset2 = value6 & 0x4a;
  if ((offset2 == 0x40) || ((handle = object, offset2 == 8)))
  {
    if (offset2 == 0x40)
    {
      handle = object;
      do
      {
        offset2 = value3 & 7;
        value3 = (value4 << 0x1d) | (value3 >> 3);
        value4 = value4 >> 3;
        handle = R8U_P(R8U_A((void *) handle) + (-1));
        *handle = *((u8 *) R8U_P(R8U_P((value5 + offset2) + 4)));
      }
      while ((value3 != 0) || (value4 != 0));
      offset = ((s32) R8U_A(object)) - ((s32) R8U_A(handle));
    }
    else
    {
      offset = 0x14;
      if ((value6 & 0x4000) == 0)
      {
        offset = 4;
      }
      handle = object;
      do
      {
        offset2 = value3 & 0xf;
        value3 = (value4 << 0x1c) | (value3 >> 4);
        value4 = value4 >> 4;
        handle = R8U_P(R8U_A((void *) handle) + (-1));
        *handle = *((u8 *) R8U_P(R8U_P((offset + value5) + offset2)));
      }
      while ((value3 != 0) || (value4 != 0));
      offset = ((s32) R8U_A(object)) - ((s32) R8U_A(handle));
    }
  }
  else
  {
    do
    {
      result = (u32) (((u64) state) >> 0x20);
      offset = gen_callee_0036c8c4((s32) state, result, 10, 0);
      handle = R8U_P(R8U_A((void *) handle) + (-1));
      *handle = *((u8 *) R8U_P(R8U_P((value5 + offset) + 4)));
      state = gen_callee_0036c2b4((s32) state, result, 10, 0);
    }
    while (state != 0);
    offset = ((s32) R8U_A(object)) - ((s32) R8U_A(handle));
  }
  return offset;
}
