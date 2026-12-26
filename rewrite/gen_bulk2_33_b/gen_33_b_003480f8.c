/* GT PSP EBOOT 0x003480f8 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_003480f8(float fvalue, float fvalue2, GenObj_33_b_arg2_dcc0bc *object3)
{
  GenFrame_003480f8 frame;
  gen_callee_003458ac(fvalue * 0.5f, &frame.f_30, &frame.f_2c);
  gen_callee_003458ac(fvalue2 * 0.5f, &frame.f_28, &frame.f_24);
  object3->f_0 = frame.f_30 * frame.f_24;
  object3->f_c = frame.f_24 * frame.f_2c;
  object3->f_4 = frame.f_2c * frame.f_28;
  object3->f_8 = -(frame.f_30 * frame.f_28);
  return;
}
