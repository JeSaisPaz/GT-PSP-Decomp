/* GT PSP EBOOT 0x0046ecf8 - leaf helper */
#include "r8u_t26.h"

GenObj_t26_arg2_5f4a0e *r8u_t26_0046ecf8(GenObj_t26_arg2_5f4a0e *object, GenObj_t26_arg1_9e8b11 *object2, GenObj_t26_arg2_5f4a0e *object3)
{
  GenFrame_0046ecf8 frame;
  frame.f_50 = object3->f_0;
  frame.f_4c = object3->f_4;
  frame.f_48 = object3->f_8;
  frame.f_44 = object3->f_c;
  frame.f_34 = object3->f_1c;
  frame.f_40 = object3->f_10;
  frame.f_3c = object3->f_14;
  frame.f_38 = object3->f_18;
  GT_LOAD_FN(GenVfn_0046ecf8_1, GT_LOAD_P(GenVt_0046ecf8_object2, object2->f_0)->f_14)(&frame.f_30, object2, &frame.f_50, 0, gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x4))), gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x8))));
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
