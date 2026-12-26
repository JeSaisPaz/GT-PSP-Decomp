/* GT PSP EBOOT 0x00348594 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00348594(void *value, float fvalue2, float fvalue3)
{
  GenFrame_00348594 frame;
  gen_callee_003484d0(frame.f_20, fvalue2, fvalue3);
  gen_callee_00347864(value, frame.f_20);
  return;
}
