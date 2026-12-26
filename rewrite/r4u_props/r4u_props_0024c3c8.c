/* GT PSP EBOOT 0x0024c3c8 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024c3c8(R4uObj_0024c3c8_value *value)
{
  if (GT_LOAD_P(void, value->f_c) == 0)
  {
    return;
  }
  r4u_callee_0024cfcc(GT_LOAD_P(void, value->f_c));
  return;
}
