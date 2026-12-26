/* GT PSP EBOOT 0x00249300 - leaf helper */
#include "r4u_io.h"

void r4u_io_00249300(R4uObj_00249300_value *value)
{
  s32 state;
  state = GT_LOAD_P(R4uObjNest_00249300_1, value->f_78)->f_c;
  if (state == 0)
  {
    return;
  }
  r4u_callee_0024cf50(state);
  return;
}
