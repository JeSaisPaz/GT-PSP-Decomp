/* GT PSP EBOOT 0x002cb5dc - destroy the director object graph and release it. */
#include "r5u_b11.h"

void r5u_b11_002cb5dc(R5uB11Dtor_002cb5dc *object)
{
  r5u_b11_dtor_body_002cb5dc(object);
  r5u_callee_00360654(object);
}
