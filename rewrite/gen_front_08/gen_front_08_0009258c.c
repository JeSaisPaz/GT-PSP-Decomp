/* GT PSP EBOOT 0x0009258c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_0009258c(GenObj_front_08_arg0_968010 *value, u32 value2)
{
  GenFrame_0009258c frame;
  frame.f_20 = value->f_58;
  frame.f_1c = value->f_5c;
  return gen_callee_25e7c4_000ad60c(&frame.f_20, value2);
}
