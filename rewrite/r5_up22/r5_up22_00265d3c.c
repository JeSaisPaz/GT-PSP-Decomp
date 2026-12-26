/* GT PSP EBOOT 0x00265d3c - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up22_00265d3c(s32 *object)
{
  s32 offset;
  offset = *object;
  *object = offset + (-1);
  if (offset == 1)
  {
    gen_callee_b18abb_00265cbc(object);
    return;
  }
  return;
}
