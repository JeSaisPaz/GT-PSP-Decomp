/* GT PSP EBOOT 0x00092724 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_00092724(GenObj_front_08_arg0_968010 *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00092724 frame;
  gen_callee_a8c57b_000f4940();
  frame.f_20 = value->f_58;
  frame.f_1c = value->f_5c;
  return gen_callee_90ec95_000ad500(&frame.f_20, value2, value3, value4);
}
