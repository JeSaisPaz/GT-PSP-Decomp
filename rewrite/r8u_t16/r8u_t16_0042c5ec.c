/* GT PSP EBOOT 0x0042c5ec - leaf helper */
#include "r8u_t16.h"

void *r8u_t16_0042c5ec(void *value, void *object2)
{
  (void) object2;
  GenFrame_0042c5ec frame;
  gen_callee2_00257a78(frame.f_20, object2);
  gen_callee3_00257a78(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}
