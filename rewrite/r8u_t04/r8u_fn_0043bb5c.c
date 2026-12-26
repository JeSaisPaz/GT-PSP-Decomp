/* GT PSP EBOOT 0x0043bb5c - translated from EBOOT decompilation */
#include "r8u_t04.h"

float r8u_fn_0043bb5c(R8uV0043bb5c_0 * self, R8uV0043bb5c_1 * other)
{
  return gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(self->f_0, other->f_0), 0.0f), gt_fpu_mul(self->f_4, other->f_4)), gt_fpu_mul(self->f_8, other->f_8));
}
