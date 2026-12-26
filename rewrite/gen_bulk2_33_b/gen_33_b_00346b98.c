/* GT PSP EBOOT 0x00346b98 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00346b98(void *value, void *value2, GenObj_33_b_arg2_5f8e73 *object3)
{
  GenFrame_00346b98 frame;
  frame.f_18 = object3->f_8;
  frame.f_20 = object3->f_0;
  frame.f_1c = object3->f_4;
  gen_callee_00346b04(value, value2, &frame.f_20);
  return;
}
