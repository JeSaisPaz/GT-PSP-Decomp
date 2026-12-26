/* GT PSP EBOOT 0x0044e7c0 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0044e7c0(GenObj_t30_arg0_dcb55e *object, float *object2, float *object3, float *object4)
{
  float fvalue;
  float fvalue2;
  fvalue = gen_callee_0044e50c(object->f_4);
  *object4 = fvalue;
  fvalue2 = (float) gen_callee_003459b8(fvalue);
  if (fvalue2 == 0.0f)
  {
    *object2 = 0;
    fvalue = gen_callee_00346430(object->f_20, object->f_28);
    *object3 = fvalue;
  }
  else
  {
    fvalue = gen_callee_00346430(gt_fpu_neg((float) object->f_24), object->f_14);
    *object2 = fvalue;
    fvalue = gen_callee_00346430(gt_fpu_neg((float) object->f_8), object->f_0);
    *object3 = fvalue;
  }
  return;
}

