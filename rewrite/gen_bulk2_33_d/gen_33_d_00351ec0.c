/* GT PSP EBOOT 0x00351ec0 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_00351ec0(u32 value, float fvalue2, float fvalue3, float fvalue4, float fvalue5, float fvalue6, float fvalue7)
{
  GenFrame_00351ec0 frame;
  gen_callee_00351e30(frame.f_50, fvalue2, fvalue3, fvalue4, fvalue5, fvalue6, fvalue7);
  gen_callee_003526e0(value, frame.f_50);
  return;
}
