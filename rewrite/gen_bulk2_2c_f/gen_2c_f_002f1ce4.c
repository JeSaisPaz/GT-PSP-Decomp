/* GT PSP EBOOT 0x002f1ce4 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f1ce4(GenObj_2c_f_arg0_0ac038 *object, GenObj_2c_f_arg1_72a687 *value2, GenObj_2c_f_arg2_5f8e73 *object3)
{
  GenFrame_002f1ce4 frame;
  u32 word;
  gen_callee_002f16d8(&frame.f_20, ((void *) value2) + 0x40, ((void *) object3) + 0xc, value2->f_c);
  object->f_0 = frame.f_20;
  object->f_4 = frame.f_1c;
  object->f_8 = frame.f_18;
  object->f_c = frame.f_14;
  object->f_10 = object3->f_0;
  object->f_14 = object3->f_4;
  word = object3->f_8;
  object->f_1c = 0;
  object->f_18 = word;
  return;
}
