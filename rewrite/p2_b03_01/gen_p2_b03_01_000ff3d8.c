/* GT PSP EBOOT 0x000ff3d8 - leaf helper */
#include "p2_b03_01.h"
s32 gen_p2_b03_01_000ff3d8(float fvalue, u32 value2)
{
  s32 state;
  s32 offset;
  float value_f;
  offset = 0;
  state = FUN_35d9_000ff350(value2, 0);
  while ((offset < state) && ((value_f = (float) FUN_72b8_000ff37c(value2, offset, 0), value_f <= fvalue)))
  {
    offset = offset + 1;
  }

  return offset;
}
