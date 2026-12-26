/* GT PSP EBOOT 0x0008724c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008724c(GenObj_front_08_arg0_3bbd2b *value, u32 value2, s32 value3, GenObj_front_08_arg3_cd63f9 *object4)
{
  GenFrame_0008724c frame;
  frame.f_9c = object4->f_4;
  frame.f_a0 = object4->f_0;
  frame.f_b0[0] = 0x12;
  if (frame.f_9c != 0)
  {
    frame.f_a0 = 0;
  }
  if (value3 != 0x481907ff)
  {
    frame.f_a8 = value2;
    frame.f_a4 = value3;
    gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
  }
  return;
}
