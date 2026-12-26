/* GT PSP EBOOT 0x0023d01c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_0023d01c(void *value, s32 value2, void *value3)
{
  s32 offset;
  offset = gen_callee_d0b5cc_00417b98(value2 + 0x14, value3);
  if ((value2 + 0x18) == offset)
  {
    gen_callee_c14ce1_0023cc34(value, gen_arrs32_004f2ed8);
  }
  else
  {
    gen_callee_b9fced_0023cc44(value, offset + 0x14);
  }
  return value;
}
