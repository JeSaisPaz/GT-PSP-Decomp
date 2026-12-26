/* GT PSP EBOOT 0x00347b00 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00347b00(float fvalue, GenObj_33_b_arg1_dcc0bc *object2, GenObj_33_b_arg1_dcc0bc *object3)
{
  GenFrame_00347b00 frame;
  float fvalue2;
  gen_callee_003458ac(fvalue * 0.5f, &frame.f_20, frame.f_1c);
  object2->f_0 = object3->f_0 * frame.f_20;
  object2->f_4 = object3->f_4 * frame.f_20;
  fvalue2 = object3->f_8;
  object2->f_c = frame.f_1c[0];
  object2->f_8 = fvalue2 * frame.f_20;
  return;
}
