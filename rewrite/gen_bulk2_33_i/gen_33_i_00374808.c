/* GT PSP EBOOT 0x00374808 - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_00374808(u32 value, void *value2)
{
  GenFrame_00374808 frame;
  frame.f_30 = value;
  frame.f_2c = gen_callee2_00331f60(gt_ptr_from_u32(value));
  frame.f_24 = 1;
  GT_STORE_P(frame.f_28 , &frame.f_30);
  frame.f_20 = frame.f_2c;
  gen_callee_00375074(value2, &frame.f_28);
  return;
}
