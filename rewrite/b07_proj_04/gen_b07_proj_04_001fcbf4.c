/* GT PSP EBOOT 0x001fcbf4 - leaf helper */
#include "b07_proj_04.h"
s32 gen_b07_proj_04_001fcbf4(u32 value, s32 value2)
{
  s32 state;
  s32 offset;
  (void) value;
  state = FUN_e520_001fcb0c(value);
  if ((state != 0) && ((offset = 0, value2 != 0)))
  {
    do
    {
      state = FUN_00164a98(state);
      offset = offset + 1;
      if (state == 0)
      {
        return state;
      }
    }
    while (value2 != offset);
  }
  return state;
}
