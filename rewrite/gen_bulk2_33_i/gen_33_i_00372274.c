/* GT PSP EBOOT 0x00372274 - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_00372274(u32 value, void *value2, GenObj_33_i_arg2_5f5451 *value3)
{
  u32 word;
  s32 offset;
  s32 result;
  u32 offset2;
  u32 *handle;
  u32 *handle2;
  u32 offset3;
  s32 offset4;
  s32 offset5;
  offset3 = value3->f_4;
  offset4 = (offset3 >> 1) - 1;
  handle2 = (void *) (((void *) value3) + 8);
  if ((-1) < offset4)
  {
    offset2 = 0;
    offset = offset4;
    do
    {
      offset2 = offset2 + 1;
      gen_callee_00372150(value, value2, handle2, offset, offset3);
      offset = offset4 - offset2;
    }
    while (offset2 != (offset3 >> 1));
  }
  offset5 = offset3 - 1;
  if (0 < offset5)
  {
    handle = ((void *) handle2) + (offset5 * 4);
    offset = 0;
    do
    {
      word = *handle2;
      result = offset5 - offset;
      *handle2 = *handle;
      *handle = word;
      offset = offset + 1;
      gen_callee_00372150(value, value2, handle2, 0, result);
      handle = ((void *) handle) + (-4);
    }
    while (offset != offset5);
  }
  return;
}
