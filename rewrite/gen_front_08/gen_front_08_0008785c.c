/* GT PSP EBOOT 0x0008785c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008785c(GenObj_front_08_arg0_3bbd2b *value, u32 value2, u32 value3)
{
  GenFrame_0008785c frame;
  frame.f_b0[0] = 0x1c;
  frame.f_a8 = value2;
  frame.f_a4 = value3;
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
}
