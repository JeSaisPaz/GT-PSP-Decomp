/* GT PSP EBOOT 0x00262e04 - leaf helper */
#include "r5_up14.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up14_00262e04(u32 value)
{
  u32 result;
  result = gen_callee_cc929d_00257c14(0x18);
  gen_callee_a1633b_00262db8(result, value);
  return result;
}
