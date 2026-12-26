/* GT PSP EBOOT 0x00092040 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00092040(GenObj_front_08_arg0_0bb8c5 *value, u32 value2, u32 value3)
{
  value->f_a8 = 0;
  gen_callee_6ecc03_00091ac4(((void *) value) + 0x70, value2, value3);
  return;
}
