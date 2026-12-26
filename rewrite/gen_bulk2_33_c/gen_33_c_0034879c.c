/* GT PSP EBOOT 0x0034879c - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034879c(u32 value, float fvalue2, float fvalue3, float fvalue4)
{
  GenFrame_0034879c frame;
  gen_callee_003486bc(frame.f_20, fvalue2, fvalue3, fvalue4);
  gen_callee_00347858(value, frame.f_20);
  return;
}
