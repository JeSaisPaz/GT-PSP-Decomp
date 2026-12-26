/* GT PSP EBOOT 0x0024b6ec - leaf helper */
#include "r4u_props.h"

void r4u_props_0024b6ec(R4uObj_0024b6ec_value *value)
{
  if (value->f_c != 0)
  {
    r4u_callee_00360654(value->f_c);
  }
  if (value->f_8 == 0)
  {
    return;
  }
  r4u_callee_00331254(value->f_8);
  return;
}
