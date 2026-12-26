/* GT PSP EBOOT 0x0029c8b8 - leaf helper */
#include "r5_up85.h"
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

u32 r5_up85_0029c8b8(float *source_object, u32 source, u32 input, u32 target)
{
  GenFrame_0029c8b8 frame;
  s32 status;
  u32 flags;
  float fvalue;
  callee_00283eec(frame.f_30, 0.0f);
  status = callee_0029c690(frame.f_30,gt_ptr_from_u32(source), input, target);
  if ((status == 0) || ((flags = 1, frame.f_30[0] == 0)))
  {
    flags = 0;
  }
  else
  {
    fvalue = callee_6289c6_00283824(frame.f_30[0]);
    *source_object = fvalue;
  }
  callee_5725f3_002579ec(frame.f_30);
  return flags;
}
