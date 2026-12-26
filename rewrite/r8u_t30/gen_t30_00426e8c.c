/* GT PSP EBOOT 0x00426e8c - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00426e8c(void *value, void *value2)
{
  for (; value != value2; value = ((void *) value) + 0xc)
  {
    gen_callee_002579ec(((void *) value) + 8);
    gen_callee2_00265d68(value);
  }

  return;
}
