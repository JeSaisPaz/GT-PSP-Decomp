/* GT PSP EBOOT 0x000b2b48 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000b2b48_op(GenObj_rem_arg1_99836e *object, GenObj_rem_arg1_99836e *object2, GenObj_rem_arg2_6be036 *value3)
{
  GenFrame_000b2b48 frame = {0};
  GenObj_rem_000b2b48_fval *entry;
  GenObj_rem_000b2b48_fval *entry2;
  float fvalue;
  frame.f_1a = object2->f_2;
  frame.f_1b = object2->f_1;
  frame.f_1c = object2->f_0;
  entry = gen_callee_000b2698(value3, &frame.f_1c);
  frame.f_20 = object->f_0;
  frame.f_1e = object->f_2;
  frame.f_1f = object->f_1;
  entry2 = gen_callee_000b2698(value3, &frame.f_20);
  fvalue = (float) gen_callee_00345d7c(((entry->f_0 - entry2->f_0) * (entry->f_0 - entry2->f_0)) + ((entry->f_4 - entry2->f_4) * (entry->f_4 - entry2->f_4)));
  return fvalue + GenAbsF(((value3->f_80 - value3->f_84) * 0.5f) - entry2->f_0);
}
