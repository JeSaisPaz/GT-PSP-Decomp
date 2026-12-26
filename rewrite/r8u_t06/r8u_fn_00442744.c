/* GT PSP EBOOT 0x00442744 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void r8u_fn_00442744(R8uV00442744_0 * self, R8uV00442744_1 * other, R8uV00442744_2 * third)
{
  float tmp;
  tmp = third->f_0;
  self->f_0 = gt_fpu_mul(tmp, other->f_0);
  self->f_4 = gt_fpu_mul(tmp, other->f_4);
  self->f_8 = gt_fpu_mul(tmp, other->f_8);
  self->f_c = gt_fpu_mul(tmp, other->f_c);
  return;
}
