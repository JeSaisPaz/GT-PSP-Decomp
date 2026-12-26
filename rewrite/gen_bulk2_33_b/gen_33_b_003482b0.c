/* GT PSP EBOOT 0x003482b0 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_003482b0(void *value, float fvalue2, float fvalue3)
{
  GenFrame_003482b0 frame;
  gen_callee_003481f0(frame.f_20, fvalue2, fvalue3);
  gen_callee_00347864(value, frame.f_20);
  return;
}
