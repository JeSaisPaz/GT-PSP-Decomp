/* GT PSP EBOOT 0x0025e22c - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_0025e22c(void *value, R4uObj_0025e22c_value2 *value2)
{
  R4uFrame_0025e22c frame;
  void *handle;
  s32 state;
  r4u_callee_002a75dc(frame.f_1c);
  r4u_callee_002a7a8c(frame.f_1c, GT_LOAD_P(R4uObjNest_0025e22c_1, value2->f_8)->f_4);
  handle = r4u_callee_002a7540(frame.f_1c);
  r4u_callee_00384f44(value, handle);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
