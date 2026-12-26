/* GT PSP EBOOT 0x0011c8a4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011c8a4(Arg0Object_b9d693 *value, void *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  Frame_0011c8a4 frame;
  float value_f;
  float scale_f;
  float ratio_f;
  GT_LOAD_FN(Vcall_0011c8a4_1, GT_LOAD_P(Vtable_0011c8a4_obj1, ((LocalView_b04_course_02_0011c8a4_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_NestedView_0011c8a4_1, value->ptr_8)->voidptr_244))->ptr_0)->ptr_24)(frame.slot_30, ((LocalView_b04_course_02_0011c8a4_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_NestedView_0011c8a4_1, value->ptr_8)->voidptr_244)), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), value6, fvalue7);
  value_f = (float) FUN_00363418(GenAddF(GenAbsF(GenDivF(frame.slot_28, 9.81f)), 1.0f));
  if (frame.slot_28 < 0.0f)
  {
    value_f = GenNegF(value_f);
  }
  ratio_f = GenMulF(value_f, 0.034906585f);
  if (value_f < 0.0f)
  {
    ratio_f = GenMulF(value_f, 0.06981317f);
  }
  if (ratio_f < (-0.17453292f))
  {
    ratio_f = -0.17453292f;
  }
  else
    if (0.17453292f < ratio_f)
  {
    ratio_f = 0.17453292f;
  }
  scale_f = FUN_0012290c(ratio_f, ((void *) value) + 0xc);
  FUN_0034b2e4(scale_f, value2);
  return;
}
