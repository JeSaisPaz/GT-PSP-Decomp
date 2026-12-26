/* GT PSP EBOOT 0x0008729c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008729c(GenObj_front_08_arg0_3bbd2b *value)
{
  GenFrame_0008729c frame;
  frame.f_b0[0] = 0x1b;
  frame.f_a8 = 0;
  frame.f_a4 = 0;
  frame.f_a0 = 0;
  frame.f_9c = 0;
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
}
