/* GT PSP EBOOT 0x000925b8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_000925b8(GenObj_front_08_arg0_968010 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenFrame_000925b8 frame;
  gen_callee_37a8ea_000f48e4(value, value2);
  frame.f_20 = value->f_58;
  frame.f_1c = value->f_5c;
  return gen_callee_44e057_000ad468(&frame.f_20, value2);
}
