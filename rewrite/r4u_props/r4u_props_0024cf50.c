/* GT PSP EBOOT 0x0024cf50 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024cf50(R4uObj_0024cf50_value *value)
{
  if (((u8) value->f_5d) == '\0')
  {
    return;
  }
  value->f_5d_u8 = 0;
  r4u_callee_00324c74(((void *) value) + 0x30);
  return;
}
