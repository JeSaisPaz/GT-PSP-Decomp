/* GT PSP EBOOT 0x002ba514 - leaf helper */
#include "r5_up97.h"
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

void r5_up97_002ba514(s32 source, u32 input, u32 target, u32 payload, u32 owner)
{
  /* 0x002ba3a4 forwards all eight GPR arg slots to varargs callee 0x0033767c. */
  callee_002ba3a4(source, source >> 0x1f, input, target, payload, owner, input, target);
  return;
}
