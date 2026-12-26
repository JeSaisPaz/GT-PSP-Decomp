/* GT PSP EBOOT 0x0029de74 - leaf helper */
#include "r5_up86.h"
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

void r5_up86_0029de74(void *value, u32 *object2)
{
  GenFrame_0029de74 frame;
  gen_callee_5e6b43_0029dc2c(value, frame.f_20);
  *object2 = frame.f_20[0];
  return;
}
