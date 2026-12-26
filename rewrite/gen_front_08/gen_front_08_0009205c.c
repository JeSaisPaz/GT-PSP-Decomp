/* GT PSP EBOOT 0x0009205c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009205c(GenObj_front_08_arg0_b454e8 *value, u32 value2, u32 value3)
{
  value->f_ec = 0;
  value->f_f0 = 0;
  gen_callee_6ecc03_00091ac4(((void *) value) + 0xb4, value2, value3);
  return;
}
