/* GT PSP EBOOT 0x003a3ac8 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a3ac8(void *value, void *value2)
{
  for (; value2 != value; value = value + 8)
  {
    r7u_callee_000835cc(value);
  }

  return;
}
