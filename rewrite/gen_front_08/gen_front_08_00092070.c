/* GT PSP EBOOT 0x00092070 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00092070(GenObj_front_08_arg0_150189 *value, u32 value2, u32 value3)
{
  value->f_ec = 1;
  value->f_f0 = 0;
  value->f_f1 = 0;
  gen_callee_7795f7_00091b80(((void *) value) + 0xb4, value2, value3);
  return;
}
