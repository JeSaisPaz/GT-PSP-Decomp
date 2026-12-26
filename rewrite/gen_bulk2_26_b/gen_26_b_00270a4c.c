/* GT PSP EBOOT 0x00270a4c - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_00270a4c(void *value, u32 value2, u32 value3)
{
  GenFrame_00270a4c frame;
  void *handle;
  handle = gen_callee_00257c20(0x18, 4);
  gen_callee_00270a08(handle, value2, value3);
  GT_STORE_P(frame.f_30[0] , handle);
  gen_callee2_00257ab8(value, frame.f_30);
  return;
}
