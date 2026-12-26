/* GT PSP EBOOT 0x000a9680 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a9680_op(GenObj_rem_arg0_64c2c6 *value, GenObj_rem_arg3_0e669a *object2, void *value3, GenObj_rem_arg3_0e669a *object4, void *value5)
{
  GenFrame_000a9680 frame;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue = gen_data_004d9108;
  fvalue4 = 1.0f;
  fvalue2 = (float) gen_callee_00346bec(value5, object4);
  fvalue3 = 0.0f;
  fvalue5 = (fvalue4 / value->f_42c) + ((fvalue2 * fvalue2) * (fvalue4 / value->f_430));
  if (fvalue5 != 0.0f)
  {
    fvalue3 = (float) gen_callee3_00346bcc(value3, object4);
    fvalue3 = ((-(fvalue + fvalue4)) * fvalue3) / fvalue5;
  }
  frame.f_3c = object4->f_4;
  frame.f_40 = object4->f_0;
  gen_callee2_00346560(fvalue3, &frame.f_40);
  object2->f_4 = frame.f_3c;
  object2->f_0 = frame.f_40;
  return;
}
