/* GT PSP EBOOT 0x00259fd0 - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_00259fd0(void *value, R4uObj_00259fd0_value2 *value2)
{
  R4uFrame_00259fd0 frame;
  r4u_callee2_00259ee8(frame.f_20, value2, value2->f_18, value2->f_1c);
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee2_002579ec(frame.f_20);
  return value;
}
