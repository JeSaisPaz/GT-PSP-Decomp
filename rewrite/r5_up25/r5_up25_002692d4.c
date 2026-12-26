/* GT PSP EBOOT 0x002692d4 - leaf helper */
#include "r5_up25.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up25_002692d4(void *source, u32 input)
{
  GenFrame_002692d4 frame;
  void *data_ptr;
  data_ptr = callee_00257c20(0x18, 4);
  callee_00269290(data_ptr, input);
  GT_STORE_P(frame.f_20[0] , data_ptr);
  callee_e7f6ce_00272ab4(source, frame.f_20);
  return;
}
