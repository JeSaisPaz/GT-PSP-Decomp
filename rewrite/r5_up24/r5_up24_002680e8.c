/* GT PSP EBOOT 0x002680e8 - leaf helper */
#include "r5_up24.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r5_up24_002680e8(GenObj_up24_arg0_5dc010 *value)
{
  GenFrame_002680e8 frame;
  u16 result;
  frame.f_20[0] = 0;
  result = gen_callee_0a0b9e_0029bcd8(GT_LOAD_P(s8, value->f_14), frame.f_20);
  return (u16) (result);
}
