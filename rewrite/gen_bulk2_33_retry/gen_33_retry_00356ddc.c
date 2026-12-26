/* GT PSP EBOOT 0x00356ddc - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_00356ddc(u32 value)
{
  GenFrame_00356ddc frame;
  volatile u8 gt_stack_pad[8];
  (void) gt_stack_pad[0];
  void *handle;
  s32 state;
  gen_callee_93a099_00470a68(frame.f_1c, value, frame.f_1f);
  handle = gen_callee_5ca759_0035de98(8);
  gen_callee_d3392a_0035ab98(handle, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00573498) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_7dd099_00470884(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  gen_callee_88a01c_0035e498(handle, gen_tbl_004d6d60, gen_arru8_0044fd7c);
}
