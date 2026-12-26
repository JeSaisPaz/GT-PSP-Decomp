/* GT PSP EBOOT 0x0024b76c - leaf helper */
#include "r4u_props.h"

void r4u_props_0024b76c(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  sceFontClose(value2);
  return;
}
