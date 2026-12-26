/* GT PSP EBOOT 0x003fca04 - leaf helper */
#include "gen_bulk2_3d_l.h"

void *gen_3d_l_003fca04(void *value, void *object2)
{
  (void) object2;
  GenFrame_003fca04 frame;
  gen_callee_00272abc(frame.f_20, object2);
  gen_callee2_00272abc(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}
