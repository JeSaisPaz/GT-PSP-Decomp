/* GT PSP EBOOT 0x00277cd0 - leaf helper */
#include "r5_up47.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up47_00277cd0(s32 value, void *object2)
{
  GenFrame_00277cd0 frame;
  gen_callee_bf0961_00265654(frame.f_20, object2);
  gen_callee_4a372d_0026623c(value + 0x18, frame.f_20);
  gen_callee_00f46b_00265d68(frame.f_20);
  return;
}
