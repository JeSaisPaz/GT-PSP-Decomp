/* GT PSP EBOOT 0x002789e8 - leaf helper */
#include "r5_up48.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up48_002789e8(void *value, u32 value2, u32 value3)
{
  GenFrame_002789e8 frame;
  (void) value2;
  gen_callee_3ddc9c_00265b3c(frame.f_20, gt_ptr_from_u32(value2));
  gen_callee_e1a574_00270a4c(frame.f_1c, frame.f_20, value3);
  gen_callee_a1b580_002785c8(value, frame.f_1c);
  gen_callee_3403e7_002579ec(frame.f_1c);
  gen_callee_00f46b_00265d68(frame.f_20);
  return;
}
