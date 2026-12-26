/* GT PSP EBOOT 0x0029c950 - leaf helper */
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

float r5_up85_0029c950(float source_f, u32 input, u32 target, u32 payload)
{
  u32 source = gt_fpu_bits(source_f);
  GenFrame_0029c950 frame;
  frame.f_20[0] = source;
  callee_0029c8b8(frame.f_20, input, target, payload);
  return gt_fpu_from_bits(frame.f_20[0]);
}
