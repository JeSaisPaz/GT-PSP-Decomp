/* GT PSP EBOOT 0x000c8058 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c8058_op(u32 value, GenObj_rem_arg1_dcc0bc *object2, void *value3)
{
  GenFrame_000c8058 frame;
  float fvalue;
  (void) value;
  frame.f_14 = object2->f_c;
  frame.f_18 = object2->f_8;
  frame.f_1c = object2->f_4;
  frame.f_20 = object2->f_0;
  gen_callee_003468d4(&frame.f_20, &frame.f_20, value3);
  fvalue = (float) gen_callee_00346744(&frame.f_20);
  gen_callee_003466a0(1.0f / GenSqrtF(fvalue), &frame.f_20);
  frame.f_30 = frame.f_20;
  frame.f_2c = frame.f_1c;
  frame.f_28 = frame.f_18;
  frame.f_24 = frame.f_14;
  gen_callee_003466a0(GenBitsF32(0x3e99999au), &frame.f_30);
  gen_callee_00346890(value3, value3, &frame.f_30);
  return;
}
