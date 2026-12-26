/* GT PSP EBOOT 0x003256c8 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_003256c8(void *value, u8 *object2, s32 value3, u32 value4, u32 value5, u32 value6)
{
  GenFrame_003256c8 frame;
  u8 *handle;
  u8 *handle2;
  (void) value4;
  handle2 = ((u8 *) object2) + value3;
  gen_callee_0032533c(value, value6 << 0x1a, (value6 << 0x1a) | (value5 >> 6), value6 >> 6);
  gen_callee_0032536c(value, frame.f_60);
  value5 = value5 & 0x3f;
  if (object2 < handle2)
  {
    do
    {
      handle = frame.f_60 + value5;
      value5 = value5 + 1;
      *object2 = (*object2) ^ (*handle);
      object2 = object2 + 1;
      if (0x3f < value5)
      {
        gen_callee_00325348(value);
        gen_callee_0032536c(value, frame.f_60);
        value5 = 0;
      }
    }
    while (handle2 != object2);
  }
  return;
}
