/* GT PSP EBOOT 0x000a8a78 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a8a78_op(GenObj_rem_arg0_ea1396 *value, GenObj_rem_arg1_0e669a *object2, GenObj_rem_arg1_0e669a *object3, GenObj_rem_arg3_c76783 *object4)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue = (float) gen_callee2_00346708(object2);
  fvalue4 = 0.0f;
  if (fvalue != 0.0f)
  {
    fvalue4 = (float) gen_callee_00346bcc(object3, object2);
    fvalue4 = fvalue4 / fvalue;
  }
  fvalue2 = (fvalue4 * object2->f_4) - object3->f_4;
  fvalue3 = (fvalue4 * object2->f_0) - object3->f_0;
  fvalue5 = -value->f_44;
  fvalue4 = ((fvalue3 * fvalue3) + (fvalue2 * fvalue2)) + (fvalue5 * fvalue5);
  if (fvalue4 == 0.0f)
  {
    object4->f_8 = 0.0f;
    object4->f_0 = 0.0f;
    object4->f_4 = 0.0f;
  }
  else
  {
    fvalue = (1.0f / GenSqrtF(fvalue4)) * (GenSqrtF(fvalue) * gen_data_004d9100);
    if (value->f_42c < fvalue)
    {
      fvalue = value->f_42c;
    }
    object4->f_8 = fvalue * fvalue5;
    object4->f_0 = fvalue * fvalue3;
    object4->f_4 = fvalue * fvalue2;
  }
  return;
}
