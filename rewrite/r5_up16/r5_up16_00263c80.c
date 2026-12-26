/* GT PSP EBOOT 0x00263c80 - leaf helper */
#include "r5_up16.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up16_00263c80(u32 value)
{
  u32 result;
  result = gen_callee_cc929d_00257c14(0xc);
  gen_callee_56da8a_00263c54(result, value);
  return result;
}
