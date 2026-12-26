/* GT PSP EBOOT 0x0025b4c0 - leaf helper */
#include "r4u_thread.h"

R4uObj_0025b4c0_value *r4u_thread_0025b4c0(R4uObj_0025b4c0_value *value, R4uObj_0025b4c0_value *value2)
{
  if (value != value2)
  {
    r4u_callee_002741d4(value, value2);
    value->f_14 = value2->f_14;
  }
  return value;
}
