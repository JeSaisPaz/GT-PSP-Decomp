/* GT PSP EBOOT 0x00261f0c - leaf helper */
#include "r5_up11.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up11_00261f0c(u32 value)
{
  u32 result;
  result = gen_callee_cc929d_00257c14(0x14);
  gen_callee_cdd7f2_00261ee0(result, value);
  return result;
}
