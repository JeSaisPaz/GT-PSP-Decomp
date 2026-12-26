/* GT PSP EBOOT 0x00262c60 - leaf helper */
#include "r5_up13.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up13_00262c60(u32 value)
{
  u32 result;
  result = gen_callee_cc929d_00257c14(0x14);
  gen_callee_a8a08d_00262c34(result, value);
  return result;
}
