/* GT PSP EBOOT 0x002c6c58 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_002c6c58(u32 value, R5uObj_002c6c58_value2 *value2)
{
  R5uFrame_002c6c58 frame;
  s32 state;
  u32 result;
  if ((value2 == 0) || ((state = r5u_callee_002c64bc(value2), state == 0)))
  {
    state = -0x7ffff000;
  }
  else
  {
    r5u_callee_002c6460(value2);
    result = r5u_callee_002cff40();
    state = r5u_callee_002c6754(value, result, frame.f_20);
    if ((-1) < state)
    {
      state = sceNpDrmSetLicenseeKey(frame.f_20);
      if (state < 0)
      {
        state = r5u_callee2_002c6144(state);
      }
      else
      {
        result = r5u_callee_0033012c(state);
        value2->f_4 = result;
        state = r5u_callee_002c6c0c(((void *) value2) + 8);
        if ((-1) < state)
        {
          r5u_callee_002c63c8(((void *) value2) + 0x22c, ((void *) value2) + 8);
          return state;
        }
      }
    }
  }
  return state;
}
