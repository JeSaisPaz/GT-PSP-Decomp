/* GT PSP EBOOT 0x0025b5e4 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025b5e4(R4uObj_0025b5e4_value *value, R4uObj_0025b5e4_value *value2)
{
  r4u_callee_002763d4(value, value2);
  if (value2 != 0)
  {
    value->f_14 = value2->f_14;
  }
  return;
}
