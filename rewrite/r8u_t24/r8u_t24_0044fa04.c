/* GT PSP EBOOT 0x0044fa04 - leaf helper */
#include "r8u_t24.h"

void r8u_t24_0044fa04(GenObj_t24_arg0_c34545 *object, float *object2, float *object3, float *object4)
{
  float result;
  float fvalue;
  result = gen_callee_0044e50c(object->f_18);
  *object3 = result;
  fvalue = gen_callee_003459b8(result);
  if (fvalue == 0.0f)
  {
    *object4 = 0.0f;
    result = gen_callee_00346430(object->f_14, object->f_10);
    *object2 = result;
  }
  else
  {
    result = gen_callee_00346430(gt_fpu_neg(object->f_c), object->f_0);
    *object4 = result;
    result = gen_callee_00346430(gt_fpu_neg(object->f_1c), object->f_20);
    *object2 = result;
  }
  return;
}

