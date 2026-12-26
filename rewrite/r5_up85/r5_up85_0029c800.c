/* GT PSP EBOOT 0x0029c800 - leaf helper */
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

u32 r5_up85_0029c800(void *source, u32 input, u32 target, u32 payload, u32 owner)
{
  GenFrame_0029c800 frame;
  s32 status;
  void *data_ptr;
  u32 flags;
  callee_002692d4(frame.f_30, gen_arru8_004fb348);
  status = callee_0029c690(frame.f_30,gt_ptr_from_u32(target), payload, owner);
  if ((status == 0) || ((flags = 1, frame.f_30[0] == 0)))
  {
    flags = 0;
  }
  else
  {
    data_ptr = callee_1af693_00267ffc(frame.f_30[0]);
    callee_00378830(source, data_ptr, input);
  }
  callee_5725f3_002579ec(frame.f_30);
  return flags;
}
