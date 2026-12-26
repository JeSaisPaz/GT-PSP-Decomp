/* GT PSP EBOOT 0x00347a68 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00347a68(u32 value, GenObj_33_b_arg1_5f8e73 *object2, void *object3)
{
  GenFrame_00347a68 frame;
  gen_callee_0034786c(value, &frame.f_20, object3);
  object2->f_4 = frame.f_1c;
  object2->f_0 = frame.f_20;
  object2->f_8 = frame.f_18;
  return;
}
