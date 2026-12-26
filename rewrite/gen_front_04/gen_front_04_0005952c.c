/* GT PSP EBOOT 0x0005952c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005952c(GenObj_front_04_arg0_b30ed2 *value)
{
  if (((u8) value->f_16) == '\0')
  {
    return;
  }
  gen_callee_5e9de0_000a2c18(((void *) value) + 0x120, ((void *) value) + 0x50);
  return;
}
