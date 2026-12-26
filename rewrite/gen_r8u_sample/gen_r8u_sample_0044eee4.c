/* GT PSP EBOOT 0x0044eee4 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_0044eee4(GenObj_r8u_sample_arg0_3da41e *object, float *object2, float *object3, float *object4)
{
  float fvalue;
  float fvalue2;
  fvalue = gen_callee_0044e50c(object->f_20);
  *object3 = fvalue;
  fvalue2 = (float) gen_callee_003459b8(fvalue);
  if (fvalue2 == 0.0f)
  {
    *object4 = 0;
    fvalue = gen_callee_00346430(object->f_18, object->f_14);
    *object2 = fvalue;
  }
  else
  {
    fvalue = gen_callee_00346430(-((float) object->f_10), object->f_0);
    *object4 = fvalue;
    fvalue = gen_callee_00346430(-((float) object->f_24), object->f_28);
    *object2 = fvalue;
  }
  return;
}
