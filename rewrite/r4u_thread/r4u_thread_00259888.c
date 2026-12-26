/* GT PSP EBOOT 0x00259888 - leaf helper */
#include "r4u_thread.h"

R4uObj_00259888_value2 *r4u_thread_00259888(R4uObj_00259888_value2 *value, R4uObj_00259888_value2 *value2)
{
  u32 word;
  if (value != value2)
  {
    r4u_callee_002741d4(value, value2);
    word = value2->f_1c;
    value->f_18 = value2->f_18;
    value->f_1c = word;
  }
  return value;
}
