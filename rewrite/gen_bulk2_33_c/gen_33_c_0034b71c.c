/* GT PSP EBOOT 0x0034b71c - leaf helper */
#include "gen_bulk2_33_c.h"
#include "../include/gt_fpu.h"

float gen_33_c_0034b71c(GenObj_33_c_arg0_c76783 *object)
{
  float fvalue;
  fvalue = (float) gen_callee_00346744(object);
  if (fvalue != 0.0f)
  {
    object->f_0 = gt_fpu_neg(object->f_0);
    object->f_4 = gt_fpu_neg(object->f_4);
    object->f_8 = gt_fpu_neg(object->f_8);
    gen_callee_003466a0(1.0f / fvalue, object);
  }
  return fvalue;
}
