/* GT PSP EBOOT 0x0044277c - leaf helper */
#include "r8u_t21.h"

void r8u_t21_0044277c(void *value, void *value2)
{
  GenFrame_0044277c frame;
  float fvalue;
  fvalue = (float) gen_callee_00442324(value2, value2);
  frame.f_20[0] = gt_fpu_div(1.0f, r8u_sqrt(fvalue));
  gen_callee_00442744(value, value2, frame.f_20);
  return;
}

