/* GT PSP EBOOT 0x00426d44 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00426d44(void *value, void *value2)
{
  for (; value != value2; value = ((void *) value) + 4)
  {
    gen_callee_002579ec(value);
  }

  return;
}
