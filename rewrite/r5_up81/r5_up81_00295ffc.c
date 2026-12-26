/* GT PSP EBOOT 0x00295ffc - leaf helper */
#include "r5_up81.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up81_00295ffc(u32 source, u32 input, u32 value3, u32 value4)
{
  u32 outcome;
  outcome = callee_002946f4(input, input, value3, value4, 0, (*((s32 *) gt_ptr_from_u32(input + 0x18)) - *((s32 *) gt_ptr_from_u32(input + 0x14))) >> 2);
  callee_00281b1c(source, outcome);
  return source;
}
