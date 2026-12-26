/* GT PSP EBOOT 0x0044e868 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0044e868(GenObj_t30_arg0_b843bc *object, float *object2, float *object3, float *object4)
{
  float fvalue;
  float fvalue2;
  fvalue = gen_callee_0044e50c(gt_fpu_neg((float) object->f_8));
  *object3 = fvalue;
  fvalue2 = (float) gen_callee_003459b8(fvalue);
  if (fvalue2 == 0.0f)
  {
    *object2 = 0;
    fvalue = gen_callee_00346430(gt_fpu_neg((float) object->f_10), object->f_14);
    *object4 = fvalue;
  }
  else
  {
    fvalue = gen_callee_00346430(object->f_18, object->f_28);
    *object2 = fvalue;
    fvalue = gen_callee_00346430(object->f_4, object->f_0);
    *object4 = fvalue;
  }
  return;
}

