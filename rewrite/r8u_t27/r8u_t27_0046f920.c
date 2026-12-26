/* GT PSP EBOOT 0x0046f920 - leaf helper */
#include "r8u_t27.h"

u32 r8u_t27_0046f920(GT_PTR32(u8) *object, void *value2, u32 value3, u32 value4)
{
  GenFrame_0046f920 frame;
  u32 offset;
  u32 *handle;
  s32 state;
  u8 *cursor;
  cursor = GT_LOAD_P(u8, *object);
  frame.f_40[0] = *((u32 *) (void *) (cursor + (-0xc)));
  frame.f_30[0] = value3;
  if (value4 <= frame.f_40[0])
  {
    frame.f_40[0] = frame.f_40[0] - value4;
    handle = frame.f_30;
    if (frame.f_40[0] <= value3)
    {
      handle = frame.f_40;
    }
    frame.f_30[0] = *handle;
    do
    {
      offset = frame.f_30[0];
      state = gen_callee_00332170(cursor + frame.f_30[0], (u8 *) value2, (s32) value4);
      frame.f_30[0] = offset - 1;
      if (state == 0)
      {
        return offset;
      }
    }
    while (frame.f_30[0] != 0xffffffff);
  }
  return 0xffffffff;
}
