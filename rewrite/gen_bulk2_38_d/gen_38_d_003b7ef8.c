/* GT PSP EBOOT 0x003b7ef8 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003b7ef8(void *value, void *value2)
{
  GenFrame_003b7ef8 frame;
  float fvalue;
  fvalue = (float) gen_callee_003b7ec4(value2, value2);
  frame.f_20[0] = 1.0f / GenSqrtF(fvalue);
  gen_callee_003b7ecc(value, value2, frame.f_20);
  return;
}
