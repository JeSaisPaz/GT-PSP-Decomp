/* GT PSP EBOOT 0x000c77f0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c77f0_op(GenObj_rem_arg0_dedf5d *value, void *value2, GenObj_rem_arg2_af9d93 *object3, void *value4)
{
  GenFrame_000c77f0 frame;
  u32 result;
  float fvalue;
  if (object3 != 0)
  {
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c77f0_1, GT_LOAD_P(GenVt_000c77f0_object3, object3->f_0)->f_10)(object3, frame.f_40, object3, value4));
    value->f_60c = GenBitsF32((u32) result);
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c77f0_2, GT_LOAD_P(GenVt_000c77f0_object3, object3->f_0)->f_14)(object3));
    value->f_610 = GenBitsF32((u32) result);
    fvalue = (float) GT_LOAD_FN(GenVfn_000c77f0_3, GT_LOAD_P(GenVt_000c77f0_object3, object3->f_0)->f_18)(object3);
    value->f_614 = value->f_610 - fvalue;
    gen_callee2_000c7668(value->f_610, value, value2, value4, &frame.f_3c);
    value->f_61c = GenBitsF32((u32) frame.f_3c);
    value->f_624 = GenBitsF32((u32) frame.f_34);
    value->f_620 = frame.f_38 + 1.4f;
    gen_callee2_000c7668(value->f_614, value, value2, value4, &frame.f_3c);
    value->f_628 = GenBitsF32((u32) frame.f_3c);
    value->f_630 = GenBitsF32((u32) frame.f_34);
    value->f_62c = frame.f_38 + 1.4f;
  }
  return;
}
