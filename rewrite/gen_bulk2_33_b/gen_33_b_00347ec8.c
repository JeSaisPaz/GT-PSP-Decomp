/* GT PSP EBOOT 0x00347ec8 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00347ec8(float fvalue, GenObj_33_b_arg1_b293d0 *object2)
{
  GenFrame_00347ec8 frame;
  gen_callee2_003458ac(fvalue * 0.5f, &frame.f_20, frame.f_1c);
  object2->f_0 = 0;
  object2->f_c = frame.f_1c[0];
  object2->f_4 = frame.f_20;
  object2->f_8 = 0;
  return;
}
