/* GT PSP EBOOT 0x000c496c - leaf helper */
#include "gen_r2_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_000c496c(GenObj_r2_sample_arg0_2111a3 *value, GenObj_r2_sample_arg1_c76783 *object2)
{
  GenFrame_000c496c frame;
  s32 state;
  float fvalue;
  frame.f_88 = object2->f_0;
  frame.f_80 = object2->f_8;
  frame.f_84 = ((float) object2->f_4) + 10.0f;
  frame.f_3c = 0xffffffff;
  frame.f_40 = 0;
  state = gen_callee_000ced10(GT_LOAD_P(void, value->f_4), &frame.f_70, &frame.f_88);
  if (state == 0)
  {
    frame.f_7c = 0;
    frame.f_78 = 0x3f800000;
    frame.f_74 = 0;
    fvalue = (float) gen_callee_00346720(&frame.f_7c);
    gen_callee_003465e8(1.0f / GenSqrtF(fvalue), &frame.f_7c);
    frame.f_a0 = frame.f_7c;
    frame.f_9c = frame.f_78;
    frame.f_98 = frame.f_74;
    gen_callee_003465e8(0.04f, &frame.f_a0);
    gen_callee_00346a34(object2, object2, &frame.f_a0);
  }
  else
  {
    object2->f_4 = gt_fpu_from_bits(frame.f_6c);
    object2->f_8 = gt_fpu_from_bits(frame.f_68);
    object2->f_0 = gt_fpu_from_bits(frame.f_70);
    frame.f_7c = frame.f_54;
    frame.f_78 = frame.f_50;
    frame.f_74 = frame.f_4c;
    fvalue = (float) gen_callee_00346720(&frame.f_7c);
    gen_callee_003465e8(1.0f / GenSqrtF(fvalue), &frame.f_7c);
    frame.f_94 = frame.f_7c;
    frame.f_90 = frame.f_78;
    frame.f_8c = frame.f_74;
    gen_callee_003465e8(0.04f, &frame.f_94);
    gen_callee_00346a34(object2, object2, &frame.f_94);
  }
  return;
}
