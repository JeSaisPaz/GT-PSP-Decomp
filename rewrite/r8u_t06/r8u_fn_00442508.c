/* GT PSP EBOOT 0x00442508 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void r8u_fn_00442508(R8uV00442508_0 * self, R8uV00442508_1 * other)
{
  self->f_0 = gt_fpu_add(self->f_0, other->f_0);
  self->f_4 = gt_fpu_add(self->f_4, other->f_4);
  self->f_8 = gt_fpu_add(self->f_8, other->f_8);
  return;
}
