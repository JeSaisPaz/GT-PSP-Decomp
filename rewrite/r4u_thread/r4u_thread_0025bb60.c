/* GT PSP EBOOT 0x0025bb60 - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_0025bb60(void *value, R4uObj_0025bb60_value2 *value2)
{
  R4uFrame_0025bb60 frame;
  r4u_callee_0025ba8c(frame.f_20, value2->f_14);
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee2_002579ec(frame.f_20);
  return value;
}
