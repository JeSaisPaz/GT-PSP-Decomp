/* GT PSP EBOOT 0x00382e58 - leaf helper */
#include "gen_bulk2_33_l.h"

void *gen_33_l_00382e58(void *value, void *object2)
{
  (void) object2;
  GenFrame_00382e58 frame;
  gen_callee_00272abc(frame.f_20, object2);
  gen_callee2_00272abc(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}
