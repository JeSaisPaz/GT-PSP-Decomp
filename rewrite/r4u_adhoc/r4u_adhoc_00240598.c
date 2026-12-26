/* GT PSP EBOOT 0x00240598 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00240598(R4uObj_00240598_value *value, u32 value2, u32 value3, u8 value4)
{
  r4u_callee_0024055c(value);
  value->f_1c = value4;
  value->f_14 = value2;
  value->f_18 = value3;
  return;
}
