/* GT PSP EBOOT 0x0009c45c - leaf helper */
#include "gen_sg2_c5.h"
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

u32 gen_sg2_c5_0009c45c(GenObj_sg2_c5_arg0_484643 *value, s32 value2, u32 *object3, float *object4)
{
  GenFrame_0009c45c frame;
  u8 word;
  GenObj_sg2_c5_0009c45c_tmp *entry;
  GenObj_sg2_c5_0009c45c_tmp2 *entry2;
  float fvalue;
  float fvalue2;
  s32 offset;
  offset = (value2 * 0x20) + 0x4f0;
  entry2 = (void *) (GT_LOAD_P(u8, value->f_c) + offset);
  entry = (void *) (GT_LOAD_P(u8, value->f_8) + offset);
  GT_STORE_P(frame.f_30 , (void *) object3);
  GT_STORE_P(frame.f_2c[0] , (void *) object4);
  if (entry->f_24 == entry2->f_24)
  {
    frame.f_54 = entry->f_14;
    frame.f_5c = entry->f_c;
    frame.f_58 = entry->f_10;
    frame.f_60 = entry->f_8;
    frame.f_4c = entry2->f_c;
    frame.f_48 = entry2->f_10;
    frame.f_44 = entry2->f_14;
    frame.f_50 = entry2->f_8;
    gen_callee_a8f0f3_0034bbbc(value->f_14, &frame.f_40, &frame.f_60, &frame.f_50);
    GT_LOAD_P(GenObj_sg2_c5_GenObjNest_0009c45c_1, frame.f_30)->f_0 = frame.f_40;
    ((u32 *) GT_LOAD_P(GenObj_sg2_c5_GenObjNest_0009c45c_1, frame.f_30))[1] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_GenObjNest_0009c45c_1 *)(__INTPTR_TYPE__) frame.f_3c);
    ((u32 *) GT_LOAD_P(GenObj_sg2_c5_GenObjNest_0009c45c_1, frame.f_30))[2] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_GenObjNest_0009c45c_1 *)(__INTPTR_TYPE__) frame.f_38);
    ((u32 *) GT_LOAD_P(GenObj_sg2_c5_GenObjNest_0009c45c_1, frame.f_30))[3] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_GenObjNest_0009c45c_1 *)(__INTPTR_TYPE__) frame.f_34);
    fvalue2 = value->f_14;
    fvalue = value->f_10;
    GT_LOAD_P(GenObj_sg2_c5_GenObjNest_0009c45c_1, frame.f_2c[0])->f_0 = gt_fpu_bits(GenAddF(GenMulF(fvalue, entry->f_18), GenMulF(fvalue2, entry2->f_18)));
    ((u32 *) GT_LOAD_P(GenObj_sg2_c5_GenObjNest_0009c45c_1, frame.f_2c[0]))[1] = gt_fpu_bits(GenAddF(GenMulF(fvalue, entry->f_1c), GenMulF(fvalue2, entry2->f_1c)));
    ((u32 *) GT_LOAD_P(GenObj_sg2_c5_GenObjNest_0009c45c_1, frame.f_2c[0]))[2] = gt_fpu_bits(GenAddF(GenMulF(fvalue, entry->f_20), GenMulF(fvalue2, entry2->f_20)));
    word = entry2->f_24_u8;
  }
  else
  {
    gen_callee_341d6f_003a9978(&frame.f_30, &entry2->f_8);
    gen_callee_c19656_003a9950(frame.f_2c, &entry2->f_18);
    word = entry2->f_24_u8;
  }
  return (u8) (word);
}
