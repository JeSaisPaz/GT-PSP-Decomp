/* GT PSP EBOOT 0x0006c870 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006c870(float value_float, GenObj_front_06_arg1_5b8cfe *value2)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_0006c870 frame;
  GT_LOAD_P(GenObj_front_06_GenObjNest_0006c870_1, value2->f_c)->f_94 = value;
  gen_callee_369d7f_0024d7b4(&frame.f_20, GT_LOAD_P(GenObj_front_06_GenObjNest_0006c870_1, value2->f_c), 3);
  frame.f_30 = frame.f_20;
  frame.f_2c = frame.f_1c;
  frame.f_28 = frame.f_18;
  frame.f_24 = frame.f_14;
  gen_callee_35b771_003466a0(GenBitsF32((u32) 0x42652ee0), &frame.f_30);
  GT_LOAD_P(GenObj_front_06_GenObjNest_0006c870_1, value2->f_c)->f_90 = frame.f_2c;
  return;
}
