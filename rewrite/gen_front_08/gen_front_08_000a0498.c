/* GT PSP EBOOT 0x000a0498 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000a0498(GenObj_front_08_arg0_83a58d *object, GenObj_front_08_arg1_c76783 *object2, GenObj_front_08_arg2_06c8fa *object3)
{
  GenFrame_000a0498 frame;
  gen_callee_451a4d_000a6504(((void *) object) + 0x20, object->f_18);
  frame.f_18 = object2->f_8;
  frame.f_20 = object2->f_0;
  frame.f_1c = object2->f_4;
  frame.f_14 = 0x3f800000;
  frame.f_50 = 0x3f800000;
  frame.f_3c = 0x3f800000;
  frame.f_28 = 0x3f800000;
  frame.f_40 = 0;
  frame.f_30 = 0;
  frame.f_4c = 0;
  frame.f_2c = 0;
  frame.f_48 = 0;
  frame.f_38 = 0;
  frame.f_44 = 0;
  frame.f_34 = 0;
  frame.f_24 = 0;
  gen_callee_22fd34_0034b2e4(object3->f_0, &frame.f_50);
  gen_callee_cb37f6_0034b3b0(gt_fpu_from_bits(object3->f_4), &frame.f_50);
  gen_callee_e0c124_0034b47c(object3->f_8, &frame.f_50);
  GT_LOAD_FN(GenVfn_000a0498_1, GT_LOAD_P(GenVt_000a0498_object, object->f_0)->f_30)(object, &frame.f_50);
  gen_callee_a4ce40_0009f718(object);
  return;
}
