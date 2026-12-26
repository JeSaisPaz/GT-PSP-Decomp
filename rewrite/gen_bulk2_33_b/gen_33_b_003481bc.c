/* GT PSP EBOOT 0x003481bc - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_003481bc(void *value, float fvalue2, float fvalue3)
{
  GenFrame_003481bc frame;
  gen_callee_003480f8(frame.f_20, fvalue2, fvalue3);
  gen_callee_00347864(value, frame.f_20);
  return;
}
