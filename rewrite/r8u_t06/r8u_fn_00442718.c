/* GT PSP EBOOT 0x00442718 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void r8u_fn_00442718(R8uV00442718_0 * self, R8uV00442718_1 * other, R8uV00442718_2 * third)
{
  float tmp;
  tmp = other->f_0;
  self->f_0 = gt_fpu_mul(tmp, third->f_0);
  self->f_4 = gt_fpu_mul(tmp, third->f_4);
  self->f_8 = gt_fpu_mul(tmp, third->f_8);
  return;
}
