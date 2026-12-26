/* GT PSP EBOOT 0x002e0488 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_002e0488(GenObj_r6_sample_arg0_6907ef *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  GenFrame_002e0488 frame;
  frame.f_50 = 0;
  frame.f_48 = (s32) *((s16 *) &GT_LOAD_P(GenObj_r6_sample_GenObjNest_002e0488_1, value->f_24)->f_0);
  frame.f_4c = value2;
  frame.f_44 = value3;
  frame.f_40 = value4;
  frame.f_3c = value5;
  gen_callee_002e45e8((s32) value->f_1a, &frame.f_50);
  return;
}
