/* GT PSP EBOOT 0x002cd7c4 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cd7c4(GenObj_2c_a_arg0_46bf8e *value, GenObj_2c_a_arg1_dcc0bc *object2)
{
  GenFrame_002cd7c4 frame;
  frame.f_60 = object2->f_0;
  frame.f_5c = object2->f_4;
  frame.f_58 = object2->f_8;
  frame.f_54 = object2->f_c;
  frame.f_50 = frame.f_60;
  frame.f_4c = frame.f_5c;
  frame.f_48 = frame.f_58;
  frame.f_44 = frame.f_54;
  frame.f_40 = frame.f_60;
  frame.f_3c = frame.f_5c;
  frame.f_38 = frame.f_58;
  frame.f_34 = frame.f_54;
  frame.f_30 = frame.f_60;
  frame.f_2c = frame.f_5c;
  frame.f_28 = frame.f_58;
  frame.f_24 = frame.f_54;
  gen_callee_003466a0(frame.f_60 * (-2.0f), &frame.f_60);
  gen_callee_003466a0(object2->f_4 * (-2.0f), &frame.f_50);
  gen_callee_003466a0(object2->f_8 * (-2.0f), &frame.f_40);
  gen_callee_003466a0(object2->f_c * (-2.0f), &frame.f_30);
  frame.f_60 = frame.f_60 + 1.0f;
  frame.f_4c = frame.f_4c + 1.0f;
  frame.f_38 = frame.f_38 + 1.0f;
  value->f_40 = frame.f_60;
  value->f_44 = frame.f_5c;
  value->f_48 = frame.f_58;
  value->f_50 = frame.f_50;
  value->f_54 = frame.f_4c;
  value->f_58 = frame.f_48;
  value->f_60 = frame.f_40;
  value->f_64 = frame.f_3c;
  value->f_68 = frame.f_38;
  value->f_6c = 0;
  value->f_70 = frame.f_30;
  value->f_74 = frame.f_2c;
  frame.f_24 = 1.0f;
  frame.f_54 = 0.0f;
  frame.f_44 = 0.0f;
  frame.f_34 = 0.0f;
  value->f_4c = 0;
  value->f_5c = 0;
  value->f_78 = frame.f_28;
  value->f_7c = 0x3f800000;
  gen_callee_0034a994(value, &value->f_40, (((void *) value) + (value->f_1c0 * 0x50)) + 0x80);
  return;
}
