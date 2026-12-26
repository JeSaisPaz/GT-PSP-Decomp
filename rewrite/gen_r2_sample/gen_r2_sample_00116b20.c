/* GT PSP EBOOT 0x00116b20 - leaf helper */
#include "gen_r2_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_00116b20(GenObj_r2_sample_arg0_214deb *value, u32 value2)
{
  GenFrame_00116b20 frame;
  void *handle;
  float fvalue;
  handle = GT_LOAD_P(GenObj_r2_sample_GenObjNest_00116b20_1, value->f_1f8);
  fvalue = (float) gen_callee_00116698(handle);
  gen_callee_001166a0((fvalue + 0.2f), gt_fpu_from_bits(0), handle);
  GT_LOAD_P(GenObj_r2_sample_GenObjNest_00116b20_1, value->f_1f8)->f_8 = value2;
  gen_callee_0012232c(GT_LOAD_P(GenObj_r2_sample_GenObjNest_00116b20_1, value->f_1f8), ((void *) value) + 0x10);
  frame.f_24 = 0x3f800000;
  frame.f_30 = 0;
  frame.f_2c = 0;
  frame.f_28 = 0;
  gen_callee_00346774(((void *) value) + 0x1e4, ((void *) value) + 0x10, &frame.f_30);
  return;
}
