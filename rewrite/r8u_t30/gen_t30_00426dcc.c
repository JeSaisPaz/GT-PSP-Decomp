/* GT PSP EBOOT 0x00426dcc - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00426dcc(s32 value, s32 value2)
{
  for (; value != value2; value = value + 0xc)
  {
    gen_callee2_002579ec(value + 4);
  }

  return;
}
