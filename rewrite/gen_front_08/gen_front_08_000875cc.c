/* GT PSP EBOOT 0x000875cc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000875cc(GenObj_front_08_arg0_2a5a7b *value, u32 value2_word, u32 value3)
{
  u8 value2 = (u8) value2_word;
  GenFrame_000875cc frame;
  if (value->f_1c == 1)
  {
    gen_callee_2fd9c4_0008def8(GT_LOAD_P(u32, value->f_14), value2);
  }
  frame.f_b0[0] = 0xb;
  frame.f_a8 = value2;
  frame.f_a4 = value3;
  return gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
}
