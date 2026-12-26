/* GT PSP EBOOT 0x00349480 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_00349480(GenObj_33_c_arg0_ee5678 *object, void *object2)
{
  GenFrame_00349480 frame;
  gen_callee_00349434(&frame.f_40, object2);
  object->f_c = frame.f_34;
  object->f_0 = frame.f_40;
  object->f_20 = frame.f_20;
  object->f_18 = frame.f_28;
  object->f_4 = frame.f_3c;
  object->f_10 = frame.f_30;
  object->f_1c = frame.f_24;
  object->f_8 = frame.f_38;
  object->f_14 = frame.f_2c;
  return;
}
