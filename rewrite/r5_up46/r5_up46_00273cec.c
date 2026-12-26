/* GT PSP EBOOT 0x00273cec - leaf helper */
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

u32 r5_up46_00273cec(u32 source, s32 *source_object, u32 input, u32 target)
{
  GenFrame_00273cec frame;
  s32 status;
  callee_00272aa0(frame.f_30);
  callee_00273c54(source, frame.f_30, gen_arru8_004f2f34, input, target);
  status = *source_object;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004ace88);
  }
  callee_0025d584(status, frame.f_30);
  return callee_002579ec(frame.f_30);
}
