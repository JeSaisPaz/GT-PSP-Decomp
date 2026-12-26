/* GT PSP EBOOT 0x0046b564 - leaf helper */
#include "r8u_t26.h"

GenObj_t26_arg0_5f4a0e *r8u_t26_0046b564(GenObj_t26_arg0_5f4a0e *object, GenObj_t26_arg1_96d571 *object2, GenObj_t26_arg2_cd63f9 *object3, u32 value4, float fvalue5)
{
  GenFrame_0046b564 frame;
  GT_LOAD_FN(GenVfn_0046b564_1, GT_LOAD_P(GenVt_0046b564_object2, object2->f_0)->f_10)(&frame.f_30, object2, object3->f_0, object3->f_4, 0, value4, fvalue5);
  object->f_4 = frame.f_2c;
  object->f_0 = frame.f_30;
  object->f_8 = frame.f_28;
  object->f_c = frame.f_24;
  object->f_10 = frame.f_20;
  object->f_14 = frame.f_1c;
  object->f_18 = frame.f_18;
  object->f_1c = frame.f_14;
  return object;
}
