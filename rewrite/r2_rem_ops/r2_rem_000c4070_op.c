/* GT PSP EBOOT 0x000c4070 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c4070_op(GenObj_rem_arg0_dcc0bc *object, void *value2)
{
  GenFrame_000c4070 frame = {0};
  float fvalue;
  frame.f_14 = object->f_c;
  frame.f_18 = object->f_8;
  frame.f_1c = object->f_4;
  frame.f_20 = object->f_0;
  gen_callee_003468d4(&frame.f_20, &frame.f_20, value2);
  fvalue = (float) gen_callee_00346744(&frame.f_20);
  gen_callee_003466a0(1.0f / GenSqrtF(fvalue), &frame.f_20);
  frame.f_30 = frame.f_20;
  frame.f_2c = frame.f_1c;
  frame.f_28 = frame.f_18;
  frame.f_24 = frame.f_14;
  gen_callee_003466a0(GenBitsF32(0x3e99999au), &frame.f_30);
  gen_callee_00346890(value2, value2, &frame.f_30);
  return;
}
