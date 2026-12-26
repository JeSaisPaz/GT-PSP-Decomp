/* GT PSP EBOOT 0x0032fd3c - leaf helper */
#include "gen_bulk2_2c_s.h"

s32 gen_2c_s_0032fd3c(u32 value, u32 value2, s32 value3)
{
  u32 offset;
  u32 offset2;
  s32 state;
  s32 state2;
  s32 state3;
  offset = (value2 + 0x3f) & 0xffffffc0;
  offset2 = (value2 + value3) & 0xffffffc0;
  if ((value2 & 0xffffffc0) < offset)
  {
    gen_callee_00476af0(value2 & 0xffffffc0, 0x40);
  }
  if (offset < offset2)
  {
    gen_callee_00476ae8(offset, offset2 - offset);
  }
  if (offset2 < (((value2 + value3) + 0x3f) & 0xffffffc0))
  {
    gen_callee_00476af0(offset2, 0x40);
  }
  do
  {
    gen_callee_0032faf4();
    gen_callee_0032facc(value);
    state = gen_callee_00476830(value, value2, value3);
    state2 = gen_callee2_0032fa7c(value);
    if ((state2 == 0) && ((state3 = gen_callee_00329e00(), state3 != 0)))
    {
      return -0x7ffdfcdf;
    }
    if ((-1) < state)
    {
      return state;
    }
  }
  while (state2 != 0);
  return state;
}
