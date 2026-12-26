/* GT PSP EBOOT 0x00248ce8 - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00248ce8(u32 value, u32 value2)
{
  (void) value;
  if (8 < value2)
  {
    value2 = 4;
  }
  return r4u_arru32_0048a8a4[value2];
}
