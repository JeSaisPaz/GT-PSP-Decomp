/* GT PSP EBOOT 0x00382e98 - leaf helper */
#include "gen_bulk2_33_l.h"

void gen_33_l_00382e98(void *value, u32 value2, void *value3)
{
  GenFrame_00382e98 frame;
  (void) value2;
  gen_callee_00265b3c(frame.f_28, gt_ptr_from_u32(value2));
  gen_callee_00281834(frame.f_30, value3);
  gen_callee_00382e58(frame.f_2c, frame.f_30);
  gen_callee_002704f0(frame.f_24, frame.f_28, frame.f_2c);
  gen_callee_002785c8(value, frame.f_24);
  gen_callee_002579ec(frame.f_24);
  gen_callee_002579ec(frame.f_2c);
  gen_callee_002579ec(frame.f_30);
  gen_callee_00265d68(frame.f_28);
  return;
}
