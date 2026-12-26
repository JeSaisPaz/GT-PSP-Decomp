/* GT PSP EBOOT 0x00268050 - leaf helper */
#include "r5_up24.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r5_up24_00268050(GenObj_up24_arg0_5dc010 *value)
{
  GenFrame_00268050 frame;
  s16 result;
  frame.f_20[0] = 0;
  result = gen_callee_0a0b9e_0029bcd8(GT_LOAD_P(s8, value->f_14), frame.f_20);
  return (s32) result;
}
