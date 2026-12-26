/* GT PSP EBOOT 0x00087800 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00087800(GenObj_front_08_arg0_3bbd2b *value)
{
  GenFrame_00087800 frame;
  frame.f_b0[0] = 0x27;
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
}
