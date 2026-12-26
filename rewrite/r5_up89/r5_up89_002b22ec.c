/* GT PSP EBOOT 0x002b22ec - leaf helper */
#include "r5_up89.h"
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

u32 r5_up89_002b22ec(void *value, u32 value2)
{
  GenFrame_002b22ec frame;
  u32 result;
  result = gen_callee_5637a3_00257c20(0x28, 4);
  gen_callee_5973d7_002b1ec8(result, value2);
  frame.f_20[0] = result;
  return gen_callee_ac41c9_0026cec8(value, frame.f_20);
}
