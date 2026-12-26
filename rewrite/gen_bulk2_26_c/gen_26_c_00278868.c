/* GT PSP EBOOT 0x00278868 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_00278868(void *value, u32 value2, u32 value3)
{
  GenFrame_00278868 frame;
  gen_callee_00270a4c(frame.f_20, value2, value3);
  gen_callee_002785c8(value, frame.f_20);
  gen_callee2_002579ec(frame.f_20);
  return;
}
