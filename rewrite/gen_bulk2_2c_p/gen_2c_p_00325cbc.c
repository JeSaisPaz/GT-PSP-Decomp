/* GT PSP EBOOT 0x00325cbc - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00325cbc(void *value, u8 *object2, u8 *object3, s32 value4, u32 value5, u32 value6)
{
  GenFrame_00325cbc frame;
  u8 *handle;
  u32 offset;
  u8 *handle2;
  handle2 = ((u8 *) object3) + value4;
  offset = value5 & 0x3f;
  gen_callee2_0032533c(value, object2, (value6 << 0x1a) | (value5 >> 6), value6 >> 6);
  gen_callee_0032536c(value, frame.f_60);
  if (object3 < handle2)
  {
    do
    {
      handle = frame.f_60 + offset;
      offset = offset + 1;
      *object2 = (*object3) ^ (*handle);
      object3 = object3 + 1;
      object2 = object2 + 1;
      if (0x3f < offset)
      {
        offset = 0;
        gen_callee_00325348(value);
        gen_callee_0032536c(value, frame.f_60);
      }
    }
    while (object3 != handle2);
  }
  return;
}
