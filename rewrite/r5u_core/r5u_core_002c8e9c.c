/* GT PSP EBOOT 0x002c8e9c - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c8e9c(s32 value, u32 value2, u32 value3)
{
  R5uFrame_002c8e9c frame;
  s32 state;
  s32 state2;
  (void) value2;
  state = scePsmfSpecifyStream(value + 0x2c8);
  if ((state == 0) && ((state2 = scePsmfGetEPWithTimestamp(value + 0x2c8, value3, frame.f_20), state2 == 0)))
  {
    return 1;
  }
  return 0;
}
