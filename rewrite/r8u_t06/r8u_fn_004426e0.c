/* GT PSP EBOOT 0x004426e0 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void r8u_fn_004426e0(R8uV004426e0_0 * self, R8uV004426e0_1 * other, R8uV004426e0_2 * third)
{
  float tmp;
  tmp = other->f_0;
  self->f_0 = gt_fpu_mul(tmp, third->f_0);
  self->f_4 = gt_fpu_mul(tmp, third->f_4);
  self->f_8 = gt_fpu_mul(tmp, third->f_8);
  self->f_c = gt_fpu_mul(tmp, third->f_c);
  return;
}
