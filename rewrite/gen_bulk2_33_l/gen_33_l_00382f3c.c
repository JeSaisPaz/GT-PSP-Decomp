/* GT PSP EBOOT 0x00382f3c - leaf helper */
#include "gen_bulk2_33_l.h"

void gen_33_l_00382f3c(void *value, u32 value2, u32 value3)
{
  GenFrame_00382f3c frame;
  void *handle;
  (void) value2;
  gen_callee_00265b3c(frame.f_20, gt_ptr_from_u32(value2));
  handle = gen_callee_00257c20(0x5c, 4);
  gen_callee_00250f3c(handle, frame.f_20, value3);
  GT_STORE_P(frame.f_1c[0] , handle);
  gen_callee_0024eab0(value, frame.f_1c);
  gen_callee_00265d68(frame.f_20);
  return;
}
