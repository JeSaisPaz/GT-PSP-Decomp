/* GT PSP EBOOT 0x002869dc - leaf helper */
#include "r5_up35.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up35_002869dc(GenObj_up35_arg0_f809e4 *value)
{
  s32 state;
  u32 result;
  u32 result2;
  s32 state2;
  result2 = value->f_1c;
  result = value->f_18;
  state = gen_callee_47e2e1_0036dc58(result, result2, 0, 0xbcb00000);
  if ((state < 1) || ((state2 = gen_callee_d6af1d_0036db30(result, result2, 0, 0x3cb00000), (-1) < state2)))
  {
    return 1;
  }
  return 0;
}
