/* GT PSP EBOOT 0x0034bbbc - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034bbbc(GenObj_33_c_arg0_b293d0 *object, void *object2, void *object3, float fvalue4)
{
  float fvalue;
  gen_callee_0034ba78(object, object2, object3, fvalue4);
  fvalue = (float) gen_callee2_00346744(object);
  if (fvalue == 0.0f)
  {
    object->f_c = 0x3f800000;
    object->f_8 = 0;
    object->f_0 = 0;
    object->f_4 = 0;
    return;
  }
  gen_callee_003466a0(1.0f / GenSqrtF(fvalue), object);
  return;
}
