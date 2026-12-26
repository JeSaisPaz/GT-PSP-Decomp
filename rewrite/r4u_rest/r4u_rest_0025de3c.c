/* GT PSP EBOOT 0x0025de3c - leaf helper */
#include "r4u_rest.h"

void r4u_rest_0025de3c(u8 *value, u32 *object2)
{
  if (((void *) (value + 0x4c)) == object2)
  {
    return;
  }
  r4u_callee_00257ad8(value + 0x4c, *object2);
  return;
}
