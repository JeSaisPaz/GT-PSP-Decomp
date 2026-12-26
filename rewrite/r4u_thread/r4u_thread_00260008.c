/* GT PSP EBOOT 0x00260008 - leaf helper */
#include "r4u_thread.h"

u32 *r4u_thread_00260008(u32 *object, u32 value2, void *value3, u32 value4, u32 value5, u32 value6)
{
  R4uFrame_00260008 frame;
  s32 state;
  u32 *handle;
  u32 result;
  r4u_callee_0025edc8(value2, value3, value4, value5, value6);
  r4u_callee_00272aa0(object);
  while (1)
  {
    while (state = r4u_callee_0025ff1c(value2, 0), state == 2)
    {
      r4u_callee_00272aa0(frame.f_30);
      r4u_callee_0025de3c(value2, frame.f_30);
      r4u_callee2_002579ec(frame.f_30);
    }

    if (state == 1)
      break;
    if (state == 0)
    {
      handle = r4u_callee_0025d5c4(value2);
      if (object != handle)
      {
        result = *handle;
        label_1:
        r4u_callee2_00257ad8(object, result);

      }
      return object;
    }
  }

  handle = r4u_callee_0025d58c(value2);
  if (object == handle)
  {
    return object;
  }
  result = *handle;
  goto label_1;
}
