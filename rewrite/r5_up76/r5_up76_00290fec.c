/* GT PSP EBOOT 0x00290fec - leaf helper */
#include "r5_up76.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up76_00290fec(void *source, u32 input, void *target)
{
  GenFrame_00290fec frame;
  frame.f_20 = input;
  callee_00272aac(frame.f_1c, &frame.f_20);
  callee_002a4168(source, target, frame.f_1c);
  callee_002579ec(frame.f_1c);
  return source;
}
