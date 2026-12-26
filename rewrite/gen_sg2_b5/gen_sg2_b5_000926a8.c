/* GT PSP EBOOT 0x000926a8 - leaf helper */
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

void *gen_sg2_b5_000926a8(GenObj_sg2_b5_arg0_968010 *value, u32 value2_word, s32 value3)
{
  u8 value2 = (u8) value2_word;
  GenFrame_000926a8 frame;
  s32 word;
  s32 result;
  gen_callee_957447_000f491c(value, value2);
  frame.f_20 = value->f_58;
  frame.f_1c = value->f_5c;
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
