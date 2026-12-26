/* GT PSP EBOOT 0x00293bdc - leaf helper */
#include "r5_up79.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up79_00293bdc(void *source)
{
  GenFrame_00293bdc frame;
  void *data_ptr;
  data_ptr = callee_583cf8_00257c20(0x18, 4);
  callee_002933bc(data_ptr, 0);
  GT_STORE_P(frame.f_20[0] , data_ptr);
  callee_e7f6ce_00272ab4(source, frame.f_20);
  return;
}
