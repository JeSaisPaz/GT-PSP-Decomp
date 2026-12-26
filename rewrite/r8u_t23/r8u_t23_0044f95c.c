/* GT PSP EBOOT 0x0044f95c - leaf helper */
#include "r8u_t23.h"

void r8u_t23_0044f95c(GenObj_t23_arg0_1ce2ed *object, float *object2, float *object3, float *object4)
{
  float result;
  float fvalue;
  result = gen_callee_0044e50c(gt_fpu_neg(object->f_1c));
  *object2 = result;
  fvalue = gen_callee_003459b8(result);
  if (fvalue == 0.0f)
  {
    *object4 = 0.0f;
    result = gen_callee_00346430(gt_fpu_neg(object->f_8), object->f_0);
    *object3 = result;
  }
  else
  {
    result = gen_callee_00346430(object->f_4, object->f_10);
    *object4 = result;
    result = gen_callee_00346430(object->f_18, object->f_20);
    *object3 = result;
  }
  return;
}

