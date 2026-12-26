/* GT PSP EBOOT 0x00421d4c - leaf helper */
#include "gen_bulk2_3d_w.h"

void *gen_3d_w_00421d4c(void *value, void *object2)
{
  GenFrame_00421d4c frame;
  gen_callee3_00272abc(frame.f_20, object2);
  gen_callee4_00272abc(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}
