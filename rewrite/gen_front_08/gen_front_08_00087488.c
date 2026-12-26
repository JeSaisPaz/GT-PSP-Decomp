/* GT PSP EBOOT 0x00087488 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00087488(GenObj_front_08_arg0_3bbd2b *value)
{
  GenFrame_00087488 frame;
  frame.f_b0[0] = 0x19;
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
}
