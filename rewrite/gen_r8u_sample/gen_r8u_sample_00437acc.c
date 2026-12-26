/* GT PSP EBOOT 0x00437acc - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_00437acc(void *value, void *value2)
{
  for (; value != value2; value = ((void *) value) + 4)
  {
    gen_callee2_002579ec(value);
  }

  return;
}
