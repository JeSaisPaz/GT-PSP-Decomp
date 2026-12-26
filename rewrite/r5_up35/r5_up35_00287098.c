/* GT PSP EBOOT 0x00287098 - leaf helper */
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

void r5_up35_00287098(void *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  GenFrame_00287098 frame;
  u32 result;
  result = gen_callee_5637a3_00257c20(0x20, 4);
  gen_callee_92466d_00286888(result, 0, value3, value4);
  frame.f_30[0] = result;
  gen_callee_e7f6ce_00272ab4(value, frame.f_30);
  return;
}
