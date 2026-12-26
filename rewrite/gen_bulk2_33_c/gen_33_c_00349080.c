/* GT PSP EBOOT 0x00349080 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_00349080(GenObj_33_c_arg0_b293d0 *object, void *object2)
{
  GenFrame_00349080 frame;
  gen_callee_0034905c(&frame.f_20, object2);
  object->f_8 = frame.f_18;
  object->f_0 = frame.f_20;
  object->f_c = frame.f_14;
  object->f_4 = frame.f_1c;
  return;
}
