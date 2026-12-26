/* GT PSP EBOOT 0x0009c628 - leaf helper */
#include "gen_sg2_chunk5.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 gen_sg2_chunk5_0009c628(GenObj_sg2_chunk5_arg0_76e9da *value, float *object2)
{
  GenFrame_0009c628 frame;
  GenObj_sg2_chunk5_0009c628_tmp *entry;
  GenObj_sg2_chunk5_0009c628_tmp *entry2;
  float fvalue;
  entry = GT_LOAD_P(GenObj_sg2_chunk5_0009c628_tmp, value->f_8);
  frame.f_50 = entry->f_34;
  entry2 = GT_LOAD_P(GenObj_sg2_chunk5_0009c628_tmp, value->f_c);
  frame.f_4c = entry->f_38;
  fvalue = value->f_14;
  frame.f_48 = entry->f_3c;
  frame.f_44 = entry->f_40;
  GT_STORE_P(frame.f_30[0] , (void *) object2);
  gen_callee_35b771_003466a0(value->f_10, &frame.f_50);
  frame.f_60 = entry2->f_34;
  frame.f_5c = entry2->f_38;
  frame.f_58 = entry2->f_3c;
  frame.f_54 = entry2->f_40;
  gen_callee_35b771_003466a0(fvalue, &frame.f_60);
  frame.f_40 = frame.f_50;
  frame.f_3c = frame.f_4c;
  frame.f_38 = frame.f_48;
  frame.f_34 = frame.f_44;
  gen_callee_29d606_00346890(&frame.f_40, &frame.f_40, &frame.f_60);
  gen_callee_2911c0_003a9aa8(frame.f_30, &frame.f_40);
  if ((((gt_fpu_from_bits(GT_LOAD_P(GenObj_sg2_chunk5_GenObjNest_0009c628_1, frame.f_30[0])->f_0) != 0.0f) || (((float *) GT_LOAD_P(GenObj_sg2_chunk5_GenObjNest_0009c628_1, frame.f_30[0]))[1] != 0.0f)) || ((fvalue = GenBitsF32((u32) 0), ((float *) GT_LOAD_P(GenObj_sg2_chunk5_GenObjNest_0009c628_1, frame.f_30[0]))[2] != 0.0f))) || (((float *) GT_LOAD_P(GenObj_sg2_chunk5_GenObjNest_0009c628_1, frame.f_30[0]))[3] != 0.0f))
  {
    fvalue = GenBitsF32((u32) 1);
  }
  return gt_fpu_bits(fvalue);
}
