/* GT PSP EBOOT 0x00087828 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00087828(GenObj_front_08_arg0_3bbd2b *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00087828 frame;
  frame.f_b0[0] = 0x17;
  frame.f_a8 = value3;
  frame.f_a4 = value4;
  frame.f_a0 = value2;
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
}
