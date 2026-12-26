/* GT PSP EBOOT 0x00087a60 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00087a60(GenObj_front_08_arg0_3732d6 *value, u32 value2, u32 value3)
{
  GenFrame_00087a60 frame;
  gen_callee_6f9c4f_000d3744(value->f_4, 1);
  frame.f_b0[0] = 0x15;
  frame.f_a8 = value2;
  frame.f_a4 = value3;
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
}
