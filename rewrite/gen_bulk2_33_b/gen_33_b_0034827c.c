/* GT PSP EBOOT 0x0034827c - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_0034827c(u32 value, float fvalue2, float fvalue3)
{
  GenFrame_0034827c frame;
  gen_callee_003481f0(frame.f_20, fvalue2, fvalue3);
  gen_callee_00347858(value, frame.f_20);
  return;
}
