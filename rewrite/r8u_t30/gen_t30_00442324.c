/* GT PSP EBOOT 0x00442324 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_t30_00442324(GenObj_t30_arg0_dcc0bc *object, GenObj_t30_arg0_dcc0bc *object2)
{
  return gt_fpu_add(gt_fpu_add(gt_fpu_add(gt_fpu_mul(object->f_0, object2->f_0), gt_fpu_mul(object->f_4, object2->f_4)), gt_fpu_mul(object->f_8, object2->f_8)), gt_fpu_mul(object->f_c, object2->f_c));
}

