/* GT PSP EBOOT 0x002f0580 - leaf helper */
#include "gen_bulk2_2c_f.h"
#include "../include/gt_fpu.h"

void gen_2c_f_002f0580(float value_f, u32 value2, GenObj_2c_f_arg2_0d6c68 *object3)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_002f0580 frame;
  GT_LOAD_FN(GenVfn_002f0580_1, GT_LOAD_P(GenVt_002f0580_object3, object3->f_0)->f_c)(frame.f_60, object3, value_f);
  gen_callee_002f0478(gt_fpu_from_bits(value), value2, frame.f_60);
  GT_LOAD_FN(GenVfn_002f0580_2, GT_LOAD_P(GenVt_002f0580_object3, object3->f_0)->f_8)(frame.f_a0, object3);
  gen_callee_002f0504(value2, frame.f_a0);
  return;
}
