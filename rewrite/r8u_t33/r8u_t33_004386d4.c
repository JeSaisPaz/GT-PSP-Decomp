/* GT PSP EBOOT 0x004386d4 - initialise embedded sub-object and callbacks. */
#include "r8u_t33.h"

void r8u_t33_004386d4(struct R8uT33CtorB *self)
{
  r8u_t33_callee_00309f38(self);
  r8u_t33_callee_00308304(&self->f_f8);
  GT_STORE_P(self->f_f8.f_18 , r8u_t33_ext_002bc290);
  self->f_f8.f_1c = 0u;
  GT_STORE_P(self->f_54 , &self->f_f8);
  GT_STORE_P(self->f_6c , r8u_t33_lab_0030c588);
  GT_STORE_P(self->f_74 , r8u_t33_lab_0030c590);
  self->f_78 = 0u;
  self->f_70 = 0u;
}
