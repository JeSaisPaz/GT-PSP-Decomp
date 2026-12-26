/* GT PSP EBOOT 0x002770e8 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_002770e8(void *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_002770e8 frame;
  void *handle;
  handle = gen_callee_00257c20(0x20, 4);
  gen_callee_0027708c(handle, value2, value3, value4);
  GT_STORE_P(frame.f_30[0] , handle);
  gen_callee_00257ab8(value, frame.f_30);
  return;
}
