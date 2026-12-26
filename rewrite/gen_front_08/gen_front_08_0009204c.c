/* GT PSP EBOOT 0x0009204c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009204c(GenObj_front_08_arg0_0bb8c5 *value, u32 value2, u32 value3)
{
  value->f_a8 = 1;
  gen_callee_7795f7_00091b80(((void *) value) + 0x70, value2, value3);
  return;
}
