/* GT PSP EBOOT 0x0006eac8 - leaf helper */
#include "gen_front_06.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006eac8(GenObj_front_06_arg0_8062a9 *value, GenObj_front_06_arg1_a80938 *value2, GenObj_front_06_arg2_d123bd *object3)
{
  GenFrame_0006eac8 frame;
  float fvalue;
  float fvalue2;
  float fvalue3;
  if (object3 != 0)
  {
    GT_LOAD_FN(GenVfn_0006eac8_1, GT_LOAD_P(GenVt_0006eac8_object3, object3->f_0)->f_a0)(object3, &frame.f_68, object3);
    GT_LOAD_FN(GenVfn_0006eac8_1, GT_LOAD_P(GenVt_0006eac8_object3, object3->f_0)->f_a4)(object3, &frame.f_5c, gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x0))));
    GT_LOAD_FN(GenVfn_0006eac8_1, GT_LOAD_P(GenVt_0006eac8_object3, object3->f_0)->f_a8)(object3, &frame.f_50, 0);
    fvalue = (float) GT_LOAD_FN(GenVfn_0006eac8_2, GT_LOAD_P(GenVt_0006eac8_object3, object3->f_0)->f_ac)(object3);
    fvalue2 = (float) GT_LOAD_FN(GenVfn_0006eac8_2, GT_LOAD_P(GenVt_0006eac8_object3, object3->f_0)->f_b0)(object3);
    if (1.0f <= fvalue)
    {
      fvalue3 = GenAddF(value->f_24, value->f_3c);
      if (fvalue3 < 1.0f)
      {
        frame.f_8c = gt_fpu_bits(frame.f_68);
        frame.f_88 = gt_fpu_bits(frame.f_64);
        frame.f_84 = gt_fpu_bits(frame.f_60);
        gen_callee_0544b7_00346a68(&frame.f_8c, &frame.f_8c, &value->f_48);
        frame.f_80 = frame.f_8c;
        frame.f_78 = frame.f_84;
        frame.f_7c = frame.f_88;
        gen_callee_5bf273_003465e8(fvalue3, &frame.f_80);
        frame.f_6c = value->f_50;
        frame.f_74 = value->f_48;
        frame.f_70 = value->f_4c;
        gen_callee_dd9125_00346a34(&frame.f_74, &frame.f_74, &frame.f_80);
        frame.f_68 = frame.f_74;
        frame.f_64 = frame.f_70;
        frame.f_60 = frame.f_6c;
        frame.f_b0 = gt_fpu_bits(frame.f_5c);
        frame.f_ac = gt_fpu_bits(frame.f_58);
        frame.f_a8 = gt_fpu_bits(frame.f_54);
        gen_callee_0544b7_00346a68(&frame.f_b0, &frame.f_b0, &value->f_54);
        frame.f_a4 = frame.f_b0;
        frame.f_a0 = frame.f_ac;
        frame.f_9c = frame.f_a8;
        gen_callee_5bf273_003465e8(fvalue3, &frame.f_a4);
        frame.f_90 = value->f_5c;
        frame.f_98 = value->f_54;
        frame.f_94 = value->f_58;
        gen_callee_dd9125_00346a34(&frame.f_98, &frame.f_98, &frame.f_a4);
        frame.f_5c = frame.f_98;
        frame.f_58 = frame.f_94;
        frame.f_54 = frame.f_90;
        frame.f_d4 = gt_fpu_bits(frame.f_50);
        frame.f_d0 = gt_fpu_bits(frame.f_4c);
        frame.f_cc = gt_fpu_bits(frame.f_48);
        gen_callee_0544b7_00346a68(&frame.f_d4, &frame.f_d4, &value->f_60);
        frame.f_c8 = frame.f_d4;
        frame.f_c4 = frame.f_d0;
        frame.f_c0 = frame.f_cc;
        gen_callee_5bf273_003465e8(fvalue3, &frame.f_c8);
        frame.f_b4 = value->f_68;
        frame.f_bc = value->f_60;
        frame.f_b8 = value->f_64;
        gen_callee_dd9125_00346a34(&frame.f_bc, &frame.f_bc, &frame.f_c8);
        frame.f_50 = frame.f_bc;
        fvalue2 = GenAddF(value->f_70, GenMulF(fvalue3, GenSubF(fvalue2, value->f_70)));
        fvalue = GenAddF(value->f_6c, GenMulF(fvalue3, GenSubF(fvalue, value->f_6c)));
        frame.f_4c = frame.f_b8;
        frame.f_48 = frame.f_b4;
      }
      frame.f_dc = frame.f_64;
      frame.f_d8 = frame.f_60;
      frame.f_e0 = frame.f_68;
      gen_callee_f13ed3_00346a68(&frame.f_e0, &frame.f_e0, &frame.f_5c);
      fvalue3 = (float) gen_callee_5996a8_00346720(&frame.f_e0);
      gen_callee_c4d2be_002f0408(value2, &frame.f_68, &frame.f_5c, &frame.f_50);
      gen_callee_b47294_002f0458(fvalue, value2);
      value2->f_3c = fvalue2;
      value2->f_38 = GenSqrtF(fvalue3);
    }
  }
  return;
}
