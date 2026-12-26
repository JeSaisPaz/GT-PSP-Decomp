/* GT PSP EBOOT 0x00092658 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_00092658(GenObj_front_08_arg0_968010 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenFrame_00092658 frame;
  gen_callee_04ec58_000f4914(value, value2);
  frame.f_20 = value->f_58;
  frame.f_1c = value->f_5c;
  return gen_callee_a608c1_000ad3cc(&frame.f_20, value2);
}
