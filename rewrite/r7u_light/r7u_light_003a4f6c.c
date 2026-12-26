/* GT PSP EBOOT 0x003a4f6c - leaf helper */
#include "r7u_light.h"

void r7u_light_003a4f6c(void *value, void *value2)
{
  for (; value2 != value; value = value + 8)
  {
    r7u_callee_0008479c(value);
  }

  return;
}
