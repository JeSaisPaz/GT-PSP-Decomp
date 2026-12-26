/* GT PSP EBOOT 0x0027bcd0 - leaf helper */
#include "r5_up50.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up50_0027bcd0(u32 *source_object)
{
  GenFrame_0027bcd0 frame;
  void *data_ptr;
  data_ptr = callee_00257c20(0x38, 4);
  callee_0027a914(data_ptr, gen_arru8_004f2fdc);
  GT_STORE_P(frame.f_20 , data_ptr);
  callee_00272ab4(frame.f_1c, &frame.f_20);
  if (source_object != frame.f_1c)
  {
    callee_421647_00257ad8(source_object, frame.f_1c[0]);
  }
  return callee_3403e7_002579ec(frame.f_1c);
}
