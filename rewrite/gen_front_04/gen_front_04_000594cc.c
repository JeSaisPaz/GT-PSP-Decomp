/* GT PSP EBOOT 0x000594cc - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_000594cc(GenObj_front_04_arg0_e0b79b *value)
{
  u32 result;
  result = 0;
  if ((value->f_16 != '\0') && (value->f_17 == '\0'))
  {
    result = gen_callee_a8c07d_000a1928(((void *) value) + 0x50);
  }
  return result;
}
