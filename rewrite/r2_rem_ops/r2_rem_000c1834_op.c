/* GT PSP EBOOT 0x000c1834 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

float r2_rem_000c1834_op(float value_f, float fvalue2, float value3_f, GenObj_rem_arg3_bf6925 *object4, GenObj_rem_arg4_cd63f9 *object5, u32 *object6)
{
  u32 value = gt_fpu_bits(value_f);
  u32 value3 = gt_fpu_bits(value3_f);
  GenFrame_000c1834 frame;
  float fvalue;
  gen_callee_001505bc(&frame.f_60);
  frame.f_30 = object5->f_0;
  frame.f_2c = object5->f_4;
  frame.f_60 = value;
  frame.f_5c = value3;
  frame.f_58 = -fvalue2;
  GT_LOAD_FN(GenVfn_000c1834_1, GT_LOAD_P(GenVt_000c1834_object4, object4->f_0)->f_8)(object4, &frame.f_60, gt_ptr_from_u32(*((u32 *) (((void *) object4) + 0x0))));
  *object6 = (u32) frame.f_34;
  fvalue = 0;
  if (frame.f_34 == 0)
  {
    object5->f_0 = frame.f_30;
    object5->f_4 = frame.f_2c;
    fvalue = gt_fpu_from_bits(frame.f_54);
  }
  return fvalue;
}
