/* GT PSP EBOOT 0x00090998 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_00090998(GenObj_front_08_arg0_5b7247 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenFrame_00090998 frame;
  gen_callee_37a8ea_000f48e4(value, value2);
  frame.f_20 = value->f_54;
  frame.f_1c = value->f_58;
  return gen_callee_44e057_000ad468(&frame.f_20, value2);
}
