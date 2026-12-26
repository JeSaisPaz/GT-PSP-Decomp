/* GT PSP EBOOT 0x002e7850 - leaf helper */
#include "gen_bulk2_2c_e.h"

s32 *gen_2c_e_002e7850(u32 value)
{
  s32 *handle;
  s32 state;
  handle = gen_callee2_002d44b4(4, 1);
  if (handle != 0)
  {
    state = sceKernelCreateSema(value, 0, 1, 1, 0);
    *handle = state;
    if ((-1) < state)
    {
      return handle;
    }
  }
  gen_callee_002e78c8(handle);
  return 0;
}
