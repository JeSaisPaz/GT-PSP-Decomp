/* GT PSP EBOOT 0x002718bc - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up44_002718bc(void *source, void *input, u32 target, u32 payload)
{
  GenFrame_002718bc frame;
  void *data_ptr;
  data_ptr = callee_583cf8_00257c20(0x1c, 4);
  callee_00271738(data_ptr, input, target, payload);
  GT_STORE_P(frame.f_30[0] , data_ptr);
  callee_002942bc(source, frame.f_30);
  return;
}
