/* GT PSP EBOOT 0x00254910 - leaf helper */
#include "r4u_st.h"

void r4u_st_00254910(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r4u_callee_00257970(value2);
  return;
}
