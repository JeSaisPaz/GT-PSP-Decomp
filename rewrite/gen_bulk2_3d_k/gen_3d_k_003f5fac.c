/* GT PSP EBOOT 0x003f5fac - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f5fac(s32 value, s32 value2, void *value3, s32 value4)
{
  GenFrame_003f5fac frame;
  s32 *handle;
  s32 result;
  s32 offset;
  frame.f_40[0] = (value2 - value) >> 3;
  frame.f_30[0] = value4;
  if ((value4 << 1) <= frame.f_40[0])
  {
    offset = value;
    do
    {
      result = offset + (frame.f_30[0] * 8);
      value = (value4 * 0x10) + offset;
      value3 = gen_callee_003f5ecc(offset, result, result, value, value3, value);
      frame.f_40[0] = (value2 - value) >> 3;
      offset = value;
    }
    while ((value4 << 1) <= frame.f_40[0]);
  }
  handle = frame.f_30;
  if (frame.f_40[0] <= frame.f_30[0])
  {
    handle = frame.f_40;
  }
  frame.f_30[0] = *handle;
  offset = value + (frame.f_30[0] * 8);
  gen_callee2_003f5ecc(value, offset, offset, value2, value3, value);
  return;
}
