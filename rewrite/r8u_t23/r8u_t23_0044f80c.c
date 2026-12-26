/* GT PSP EBOOT 0x0044f80c - leaf helper */
#include "r8u_t23.h"

void r8u_t23_0044f80c(GenObj_t23_arg0_7cbad2 *object, float *object2, float *object3, float *object4)
{
  float result;
  float fvalue;
  result = gen_callee_0044e50c(object->f_14);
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
    result = gen_callee_00346430(gt_fpu_neg(object->f_8), object->f_20);
    *object3 = result;
    result = gen_callee_00346430(gt_fpu_neg(object->f_c), object->f_10);
    *object4 = result;
  }
  return;
}

