/* GT PSP EBOOT 0x00274964 - leaf helper */
#include "r5_up46.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up46_00274964(u32 *source_object)
{
  GenFrame_00274964 frame;
  void *data_ptr;
  data_ptr = callee_00257c20(0x14, 4);
  callee_00272b04(data_ptr);
  GT_STORE_P(frame.f_20 , data_ptr);
  callee_00272aac(frame.f_1c, &frame.f_20);
  if (source_object != frame.f_1c)
  {
    callee_421647_00257ad8(source_object, frame.f_1c[0]);
  }
  return callee_002579ec(frame.f_1c);
}
