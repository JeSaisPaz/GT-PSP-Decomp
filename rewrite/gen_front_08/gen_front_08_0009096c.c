/* GT PSP EBOOT 0x0009096c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_0009096c(GenObj_front_08_arg0_5b7247 *value, u32 value2)
{
  GenFrame_0009096c frame;
  frame.f_20 = value->f_54;
  frame.f_1c = value->f_58;
  return gen_callee_25e7c4_000ad60c(&frame.f_20, value2);
}
