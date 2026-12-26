/* GT PSP EBOOT 0x0024f134 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0024f134(s32 value, u8 *object2, void *value3)
{
  R4uFrame_0024f134 frame;
  s32 state;
  state = r4u_callee_004191ac(value + 0x38, value3);
  if ((value + 0x3c) == state)
  {
    return r4u_callee_002795fc(value, object2, value3);
  }
  else
  {
    r4u_callee_00251e14(frame.f_20, value3);
    if (((void *) object2) != frame.f_20)
    {
      r4u_callee_00257ad8(object2, frame.f_20[0]);
    }
    return r4u_callee_002579ec(frame.f_20);
  }
}
