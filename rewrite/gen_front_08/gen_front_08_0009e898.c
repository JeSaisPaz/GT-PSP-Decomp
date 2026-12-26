/* GT PSP EBOOT 0x0009e898 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_0009e898(u32 value, u32 value2, u32 value3)
{
  GenFrame_0009e898 frame;
  frame.f_18 = 0;
  frame.f_17 = 0;
  frame.f_20 = 0;
  frame.f_1c = value3;
  return gen_callee_49da0e_0009e6e0(value, value2, &frame.f_20);
}
