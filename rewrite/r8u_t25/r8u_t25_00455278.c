/* GT PSP EBOOT 0x00455278 - leaf helper */
#include "r8u_t25.h"

void *r8u_t25_00455278(GenObj_t25_arg0_bdfc10 *object, GenObj_t25_arg2_cd63f9 *object2, GenObj_t25_arg2_cd63f9 *object3, u8 value4)
{
  GenFrame_00455278 frame;
  frame.f_38 = object3->f_0;
  frame.f_2c = object2->f_4;
  frame.f_30 = object2->f_0;
  frame.f_34 = object3->f_4;
  return GT_LOAD_FN(GenVfn_00455278_1, GT_LOAD_P(GenVt_00455278_object, object->f_0)->f_c)(object, &frame.f_30, &frame.f_38, value4);
}
