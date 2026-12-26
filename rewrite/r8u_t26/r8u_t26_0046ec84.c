/* GT PSP EBOOT 0x0046ec84 - leaf helper */
#include "r8u_t26.h"

GenObj_t26_arg0_5f4a0e *r8u_t26_0046ec84(GenObj_t26_arg0_5f4a0e *object, GenObj_t26_arg1_ba07e7 *object2)
{
  GenFrame_0046ec84 frame;
  GT_LOAD_FN(GenVfn_0046ec84_1, GT_LOAD_P(GenVt_0046ec84_object2, object2->f_0)->f_10)(&frame.f_30, object2);
  object->f_0 = frame.f_30;
  object->f_4 = frame.f_2c;
  object->f_8 = frame.f_28;
  object->f_c = frame.f_24;
  object->f_10 = frame.f_20;
  object->f_14 = frame.f_1c;
  object->f_18 = frame.f_18;
  object->f_1c = frame.f_14;
  return object;
}
