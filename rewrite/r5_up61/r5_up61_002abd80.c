/* GT PSP EBOOT 0x002abd80 - leaf helper */
#include "r5_up61.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up61_002abd80(GenObj_up61_arg0_20cc72 *value)
{
  s16 state;
  u64 result;
  state = value->f_14;
  result = gen_callee_314a47_0036dce0((s32) state);
  if (state < 0)
  {
    gen_callee_26c1d8_0036d328((s32) result, (s32) (((u64) result) >> 0x20), 0, 0x40f00000);
  }
  return;
}
