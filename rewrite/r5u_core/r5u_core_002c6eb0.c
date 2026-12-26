/* GT PSP EBOOT 0x002c6eb0 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_002c6eb0(u32 value, void *value2, R5uObj_002c6eb0_object3 *object3)
{
  R5uFrame_002c6eb0 frame;
  s32 state;
  if ((value2 != 0) && ((state = r5u_callee2_002c64bc(value2), state != 0)))
  {
    if (object3 == 0)
    {
      return -0x7ffff000;
    }
    if (object3->f_4 != 0)
    {
      state = r5u_callee_002c6674(value, value2, frame.f_a8, 0x81);
      if (state < 0)
      {
        return state;
      }
      state = r5u_callee_002c6da8(value, frame.f_a8, &frame.f_b0);
      if ((-1) < state)
      {
        frame.f_ac = 0;
        state = r5u_callee_002c6e20(value, frame.f_b0, &frame.f_ac);
        if (((-1) < state) && ((state = -0x7fffeffd, frame.f_ac <= ((u32) object3->f_4))))
        {
          state = r5u_callee_002c6880(value, frame.f_b0, object3->f_0, frame.f_ac, ((void *) object3) + 8);
        }
      }
      if (frame.f_b0 < 0)
      {
        return state;
      }
      sceIoClose();
      return state;
    }
  }
  return -0x7ffff000;
}
