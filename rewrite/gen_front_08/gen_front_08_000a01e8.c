/* GT PSP EBOOT 0x000a01e8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000a01e8(GenObj_front_08_arg0_d30881 *value, u32 value2)
{
  value->f_2fc = value2;
  gen_callee_2e8c2e_000a199c(((void *) value) + 8, value2);
  return;
}
