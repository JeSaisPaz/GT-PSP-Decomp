/* GT PSP EBOOT 0x00347f18 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00347f18(void *value, float fvalue2)
{
  GenFrame_00347f18 frame;
  gen_callee_00347ec8(frame.f_20, fvalue2);
  gen_callee_003476b0(value, value, frame.f_20);
  return;
}
