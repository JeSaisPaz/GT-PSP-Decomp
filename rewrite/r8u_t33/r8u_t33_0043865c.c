/* GT PSP EBOOT 0x0043865c - initialise a callback slot. */
#include "r8u_t33.h"

void r8u_t33_0043865c(struct R8uT33CtorA *self)
{
  r8u_t33_callee_00308304(self);
  GT_STORE_P(self->f_18 , r8u_t33_ext_002bc290);
  self->f_1c = 0u;
}
