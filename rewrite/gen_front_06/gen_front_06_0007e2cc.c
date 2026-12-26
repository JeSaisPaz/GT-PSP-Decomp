/* GT PSP EBOOT 0x0007e2cc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007e2cc(GenObj_front_06_arg0_dcc0bc *object, GenObj_front_06_arg1_8a036e *value2)
{
  GenFrame_0007e2cc frame;
  float fvalue;
  object->f_0 = value2->f_10;
  frame.f_14 = 0;
  object->f_4 = value2->f_14;
  object->f_8 = value2->f_18;
  object->f_c = value2->f_1c;
  frame.f_18 = value2->f_38;
  frame.f_20 = value2->f_30;
  frame.f_1c = value2->f_34;
  fvalue = (float) gen_callee_f611e3_003467ec(object, &frame.f_20);
  object->f_c = GenNegF(fvalue);
  return;
}
