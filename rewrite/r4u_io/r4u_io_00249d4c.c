/* GT PSP EBOOT 0x00249d4c - leaf helper */
#include "r4u_io.h"

void r4u_io_00249d4c(R4uObj_00249d4c_value *value)
{
  s32 state;
  state = value->f_a4;
  value->f_a4_u32 = 0;
  if (state == 0)
  {
    return;
  }
  r4u_callee_00331254(state);
  return;
}
