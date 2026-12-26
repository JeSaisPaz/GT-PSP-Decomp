/* GT PSP EBOOT 0x0024c3e4 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024c3e4(R4uObj_0024c3e4_value *value)
{
  if (value->f_c == 0)
  {
    return;
  }
  r4u_callee_0024cf50(value->f_c);
  return;
}
