/* GT PSP EBOOT 0x0034849c - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_0034849c(void *value, float fvalue2, float fvalue3)
{
  GenFrame_0034849c frame;
  gen_callee_003483dc(frame.f_20, fvalue2, fvalue3);
  gen_callee_00347864(value, frame.f_20);
  return;
}
