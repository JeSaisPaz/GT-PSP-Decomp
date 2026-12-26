/* GT PSP EBOOT 0x0034b798 - leaf helper */
#include "gen_bulk2_33_c.h"

float gen_33_c_0034b798(GenObj_33_c_arg1_dcc0bc *object, GenObj_33_c_arg1_dcc0bc *object2)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue2 = (float) gen_callee2_00346744(object2);
  if (fvalue2 != 0.0f)
  {
    fvalue = object2->f_4;
    fvalue4 = object2->f_8;
    fvalue3 = object2->f_c;
    object->f_0 = -object2->f_0;
    object->f_4 = -fvalue;
    object->f_8 = -fvalue4;
    object->f_c = fvalue3;
    gen_callee_003466a0(1.0f / fvalue2, object);
  }
  return fvalue2;
}
