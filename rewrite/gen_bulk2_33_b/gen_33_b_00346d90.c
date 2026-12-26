/* GT PSP EBOOT 0x00346d90 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00346d90(void *value, void *value2, GenObj_33_b_arg2_cd63f9 *object3)
{
  GenFrame_00346d90 frame;
  frame.f_1c = object3->f_4;
  frame.f_20 = object3->f_0;
  gen_callee_00346c9c(value, value2, &frame.f_20);
  return;
}
