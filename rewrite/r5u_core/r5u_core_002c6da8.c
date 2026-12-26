/* GT PSP EBOOT 0x002c6da8 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c6da8(u32 value, s32 value2, s32 *object3)
{
  s32 state;
  u32 result;
  (void) value;
  if ((value2 == 0) || (object3 == 0))
  {
    return 0x80001000;
  }
  state = sceIoOpen(value2, 0x40000001, 0);
  if ((-1) < state)
  {
    *object3 = state;
    state = sceNpDrmEdataSetupKey(state);
    if ((-1) < state)
    {
      return 0;
    }
  }
  result = r5u_callee_002c6144(state);
  return result;
}
