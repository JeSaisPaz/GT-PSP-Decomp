/* GT PSP EBOOT 0x00092608 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_00092608(GenObj_front_08_arg0_968010 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenFrame_00092608 frame;
  gen_callee_d488d2_000f48fc(value, value2);
  frame.f_20 = value->f_58;
  frame.f_1c = value->f_5c;
  return gen_callee_4e43e8_000ad4b4(&frame.f_20, value2);
}
