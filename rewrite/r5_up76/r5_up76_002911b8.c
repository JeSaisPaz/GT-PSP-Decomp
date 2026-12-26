/* GT PSP EBOOT 0x002911b8 - leaf helper */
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

void r5_up76_002911b8(void *source, u32 input)
{
  GenFrame_002911b8 frame;
  void *data_ptr;
  data_ptr = callee_00257c20(0x24, 4);
  callee_00290564(data_ptr, 0, input, 0x10);
  GT_STORE_P(frame.f_20[0] , data_ptr);
  callee_e7f6ce_00272ab4(source, frame.f_20);
  return;
}
