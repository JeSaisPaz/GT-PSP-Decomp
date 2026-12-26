/* GT PSP EBOOT 0x00263810 - leaf helper */
#include "r5_up15.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void *r5_up15_00263810(u32 value1, u32 value2)
{
  void *result;
  result = gen_callee_3cb09e_00257c14(0x10);
  gen_callee_8940d3_002637e4(result, 0, value1, value2);
  return result;
}
