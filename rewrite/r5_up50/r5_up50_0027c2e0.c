/* GT PSP EBOOT 0x0027c2e0 - leaf helper */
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

u32 r5_up50_0027c2e0(u32 source, u32 *source_object, u32 input)
{
  GenFrame_0027c2e0 frame;
  void *data_ptr;
  data_ptr = callee_00257c20(0x1c, 4);
  callee_0027c608(data_ptr, input, source);
  GT_STORE_P(frame.f_30 , data_ptr);
  callee_0027cb54(frame.f_2c, &frame.f_30);
  if (source_object != frame.f_2c)
  {
    callee_421647_00257ad8(source_object, frame.f_2c[0]);
  }
  return callee_3403e7_002579ec(frame.f_2c);
}
