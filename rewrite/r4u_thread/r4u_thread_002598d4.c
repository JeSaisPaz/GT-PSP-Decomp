/* GT PSP EBOOT 0x002598d4 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_002598d4(R4uObj_002598d4_value *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  value->f_18 = value3;
  value->f_1c = value4;
  return;
}
