/* GT PSP EBOOT 0x0044faac - leaf helper */
#include "r8u_t24.h"

void r8u_t24_0044faac(GenObj_t24_arg0_2dbe2a *object, float *object2, float *object3, float *object4)
{
  float result;
  float fvalue;
  result = gen_callee_0044e50c(object->f_18);
  *object2 = result;
  fvalue = gen_callee_003459b8(result);
  if (fvalue == 0.0f)
  {
    *object3 = 0.0f;
    result = gen_callee_00346430(object->f_4, object->f_0);
    *object4 = result;
  }
  else
  {
    result = gen_callee_00346430(gt_fpu_neg(object->f_8), object->f_28);
    *object3 = result;
    result = gen_callee_00346430(gt_fpu_neg(object->f_10), object->f_14);
    *object4 = result;
  }
  return;
}

