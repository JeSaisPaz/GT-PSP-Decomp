/* GT PSP EBOOT 0x002ad9b0 - leaf helper */
#include "r5_up63.h"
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

void r5_up63_002ad9b0(void *source, u32 input)
{
  GenFrame_002ad9b0 frame;
  void *data_ptr;
  data_ptr = callee_00257c20(0x18, 4);
  callee_002ad37c(data_ptr, (u8) (input & 0xff));
  GT_STORE_P(frame.f_20[0] , data_ptr);
  callee_00272ab4(source, frame.f_20);
  return;
}
