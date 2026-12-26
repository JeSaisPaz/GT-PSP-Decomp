/* GT PSP EBOOT 0x0025d838 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_0025d838(R4uObj_0025d838_value *value, R4uObj_0025d838_value2 *value2)
{
  s32 state;
  r4u_callee2_002a2404(value2, ((void *) value) + 8);
  if (0xb < value2->f_28)
  {
    state = r4u_callee2_002a24dc(value2);
    value->f_c = state == 1;
  }
  return;
}
