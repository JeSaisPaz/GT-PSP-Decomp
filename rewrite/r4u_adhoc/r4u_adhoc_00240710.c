/* GT PSP EBOOT 0x00240710 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00240710(R4uObj_00240710_value *value, void *value2)
{
  if (GT_LOAD_P(void, value->f_14) == 0)
  {
    return;
  }
  r4u_callee_00378830(GT_LOAD_P(void, value->f_14), value2, value->f_18 + (-1));
  return;
}
