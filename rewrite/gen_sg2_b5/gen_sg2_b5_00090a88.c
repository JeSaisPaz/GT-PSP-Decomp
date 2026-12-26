/* GT PSP EBOOT 0x00090a88 - leaf helper */
#include "gen_sg2_b5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void *gen_sg2_b5_00090a88(GenObj_sg2_b5_arg0_5b7247 *value, u32 value2_word, s32 value3)
{
  u8 value2 = (u8) value2_word;
  GenFrame_00090a88 frame;
  s32 word;
  s32 result;
  gen_callee_957447_000f491c(value, value2);
  frame.f_20 = value->f_54;
  frame.f_1c = value->f_58;
  word = 0;
  result = 0;
  if ((value2 == '\0') || ((result = value3, (-1) < value3)))
  {
    return gen_callee_4e84c1_000ad658(&frame.f_20, result);
  }
  else
  {
    return gen_callee_3b560a_000ad418(&frame.f_20);
  }
}
