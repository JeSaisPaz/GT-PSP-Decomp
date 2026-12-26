/* GT PSP EBOOT 0x0008f7e0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008f7e0(GenObj_front_08_arg0_de85aa *value)
{
  GenFrame_0008f7e0 frame;
  u8 word;
  gen_callee_a875ed_003304e0(((void *) value) + 4);
  word = value->f_2;
  value->f_2 = value->f_1;
  value->f_1 = word;
  gen_callee_bdf83c_0033057c(((void *) value) + 4);
  if (value->f_2c == 1)
  {
    value->f_2c = 0;
    frame.f_b0[0] = 0x1a;
    frame.f_a8 = 0;
    frame.f_a4 = 0;
    frame.f_a0 = 0;
    frame.f_9c = 0;
    gen_callee_70364a_0008f49c(value, frame.f_b0);
  }
  return;
}
