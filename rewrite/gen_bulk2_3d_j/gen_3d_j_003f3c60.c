/* GT PSP EBOOT 0x003f3c60 - leaf helper */
#include "gen_bulk2_3d_j.h"

void *gen_3d_j_003f3c60(void *value, void *object2)
{
  (void) object2;
  GenFrame_003f3c60 frame;
  gen_callee2_00272abc(frame.f_20, object2);
  gen_callee3_00272abc(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}
