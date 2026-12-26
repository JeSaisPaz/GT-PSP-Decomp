/* GT PSP EBOOT 0x00382be8 - leaf helper */
#include "gen_bulk2_33_l.h"

void gen_33_l_00382be8(u32 value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  GenFrame_00382be8 frame;
  (void) value2;
  gen_callee_00265b3c(frame.f_30, gt_ptr_from_u32(value2));
  gen_callee_0024f5a4(value, frame.f_30, value3, value4, value5);
  gen_callee_00265d68(frame.f_30);
  return;
}
