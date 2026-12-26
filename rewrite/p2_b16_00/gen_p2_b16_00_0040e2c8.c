/* GT PSP EBOOT 0x0040e2c8 - leaf helper */
#include "p2_b16_00.h"
s32 gen_p2_b16_00_0040e2c8(Arg0Object_e295ef *value, s32 value2, s32 value3)
{
  Frame_0040e2c8 frame;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 state;
  state = (value->s32_4 - value3) >> 4;
  delta = value2;
  if (0 < state)
  {
    distance = 0;
    offset = value3;
    do
    {
      distance = distance + 1;
      FUN_fb5b_001f7570(delta, offset);
      offset = offset + 0x10;
      delta = delta + 0x10;
    }
    while (state != distance);
  }
  FUN_0040e284(delta, value->u32_4, frame.slot_40);
  value->u32_4 = value->s32_4 - ((value3 - value2) & 0xfffffff0U);
  return value2;
}
