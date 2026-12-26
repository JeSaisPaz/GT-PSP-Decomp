/* GT PSP EBOOT 0x0024055c - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_0024055c(R4uObj_0024055c_value *value)
{
  u32 result;
  if (((u8) value->f_1c) != '\0')
  {
    result = value->f_14;
    value->f_14 = 0;
    r4u_callee_00331254(result);
    value->f_1c_u8 = 0;
    value->f_18 = 0;
  }
  return;
}
