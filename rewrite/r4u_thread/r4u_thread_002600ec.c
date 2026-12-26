/* GT PSP EBOOT 0x002600ec - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_002600ec(R4uObj_002600ec_value *value, u8 *object2)
{
  R4uFrame_002600ec frame;
  s32 state;
  u8 *handle;
  u32 word;
  word = 0;
  handle = (void *) (&value->f_4c);
  state = value->f_50;
  if (state == 2)
  {
    if (object2 != handle)
    {
      r4u_callee_00257ad8(object2, value->f_4c);
    }
    r4u_callee_00272aa0(frame.f_20);
    word = 1;
    if (((void *) handle) != frame.f_20)
    {
      r4u_callee_00257ad8(handle, frame.f_20[0]);
    }
    r4u_callee2_002579ec(frame.f_20);
    r4u_callee2_0025ff1c(value, 0);
    state = value->f_50;
  }
  if (state == 1)
  {
    r4u_callee2_0025d58c(value);
    r4u_callee_0025d5d4(value, 0);
  }
  return word;
}
