/* GT PSP EBOOT 0x00283e8c - leaf helper */
#include "r5_up32.h"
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

u32 r5_up32_00283e8c(float value_f, void *value2)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_00283e8c frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_bb8837_00283708(handle, value_f);
  GT_STORE_P(frame.f_30[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value2, frame.f_30);
}
