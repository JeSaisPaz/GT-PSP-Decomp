/* GT PSP EBOOT 0x00090b04 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_00090b04(GenObj_front_08_arg0_5b7247 *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00090b04 frame;
  gen_callee_a8c57b_000f4940();
  frame.f_20 = value->f_54;
  frame.f_1c = value->f_58;
  return gen_callee_90ec95_000ad500(&frame.f_20, value2, value3, value4);
}
