/* GT PSP EBOOT 0x00280910 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_00280910(void *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00280910 frame;
  void *handle;
  handle = gen_callee_00257c20(0x20, 4);
  gen_callee_002805c8(handle, value2, value3, value4);
  GT_STORE_P(frame.f_30[0] , handle);
  gen_callee_00257ab8(value, frame.f_30);
  return;
}
