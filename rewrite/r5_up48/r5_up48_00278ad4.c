/* GT PSP EBOOT 0x00278ad4 - leaf helper */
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

void r5_up48_00278ad4(u32 value, u32 value2, u32 value3)
{
  GenFrame_00278ad4 frame;
  gen_callee_e93c70_00265b3c(frame.f_20, gt_ptr_from_u32(value2)); /* symbol string built in the frame slot */
  gen_callee_51e95a_00278a54(value, frame.f_20, value3);
  gen_callee_00f46b_00265d68(frame.f_20);
  return;
}
