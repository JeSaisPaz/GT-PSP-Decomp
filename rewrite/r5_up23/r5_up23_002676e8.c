/* GT PSP EBOOT 0x002676e8 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r5_up23_002676e8(void *source, u32 input)
{
  GenFrame_002676e8 frame;
  void *data_ptr;
  data_ptr = callee_00257c20(0x24, 4);
  callee_00267590(data_ptr, input);
  GT_STORE_P(frame.f_20[0] , data_ptr);
  return callee_0026de10(source, frame.f_20);
}
