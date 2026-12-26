/* GT PSP EBOOT 0x002fac54 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002fac54(float fvalue, GenObj_2c_retry_arg1_f30539 *value2, u32 value3, void *value4)
{
  GenFrame_002fac54 frame;
  float fvalue2;
  float fvalue3;
  u64 result;
  fvalue2 = GT_LOAD_P(GenObj_2c_retry_GenObjNest_002fac54_1, value2->f_d8)->f_60;
  if (fvalue2 != 0.0f)
  {
    frame.f_58 = gen_callee_a86b31_00441e40(fvalue2, value3);
    frame.f_40 = frame.f_58;
    gen_callee_23284c_00442718(frame.f_50, &frame.f_58, (s32) (((u64) frame.f_58) >> 0x20));
    gen_callee_0e6aad_00442508(((void *) value2) + 0x38, frame.f_50);
    gen_callee_46e5b3_00442508(((void *) value2) + 0x44, value4);
    result = gen_callee_16c86b_00441e2c(((void *) value2) + 0x5c, ((void *) value2) + 0x44);
    frame.f_40 = result;
    gen_callee_c4a24b_004428e4(((void *) value2) + 0x50, (s32) result, (s32) (((u64) result) >> 0x20));
    fvalue3 = value2->f_d4;
    fvalue2 = (float) gen_callee_d9c0b7_004420c4(frame.f_50);
    value2->f_d4 = GenAddF(fvalue3, GenMulF(fvalue2, fvalue));
  }
  return;
}
