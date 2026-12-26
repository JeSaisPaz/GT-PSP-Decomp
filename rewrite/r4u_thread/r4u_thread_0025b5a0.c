/* GT PSP EBOOT 0x0025b5a0 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025b5a0(R4uObj_0025b5a0_value *value)
{
  s32 state;
  u64 result;
  state = value->f_14;
  result = r4u_callee_0036dce0(state);
  if (state < 0)
  {
    r4u_callee_0036d328((s32) result, (s32) (((u64) result) >> 0x20), 0, 0x41f00000);
  }
  return;
}
