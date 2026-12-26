/* GT PSP EBOOT 0x00348560 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00348560(u32 value, float fvalue2, float fvalue3)
{
  GenFrame_00348560 frame;
  gen_callee_003484d0(frame.f_20, fvalue2, fvalue3);
  gen_callee_00347858(value, frame.f_20);
  return;
}
