/* GT PSP EBOOT 0x0029c3c0 - leaf helper */
#include "r5_up85.h"
#include "../include/gt_fpu.h"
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

float r5_up85_0029c3c0(float source_f, u32 input)
{
  u32 source = gt_fpu_bits(source_f);
  GenFrame_0029c3c0 frame;
  frame.f_20[0] = source;
  callee_0029c27c(frame.f_20,gt_ptr_from_u32(input));
  return gt_fpu_from_bits(frame.f_20[0]);
}
