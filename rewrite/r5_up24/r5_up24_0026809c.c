/* GT PSP EBOOT 0x0026809c - leaf helper */
#include "r5_up24.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u64 r5_up24_0026809c(GenObj_up24_arg0_5dc010 *value)
{
  GenFrame_0026809c frame;
  frame.f_20[0] = 0;
  return gen_callee_114f95_0029b9cc(GT_LOAD_P(s8, value->f_14), frame.f_20);
}
