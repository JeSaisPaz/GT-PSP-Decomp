/* GT PSP EBOOT 0x0000a0f8 - leaf helper */
#include "gen_sg2_b1.h"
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

float gen_sg2_b1_0000a0f8(float fvalue, float value2, float fvalue3, GenObj_sg2_b1_arg3_649468 *object4, u32 value5, u32 value6, s32 value7)
{
  GenObj_sg2_b1_0000a0f8_ptr *entry;
  float fvalue2;
  entry = (void *) ((GenObj_sg2_b1_GenObjNest_0000a0f8_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b1_0000a0f8_ptr, object4->f_0)) + (((value7 - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_b1_0000a0f8_ptr, object4->f_0)->f_8) + (-1))) * 0x10))));
  gen_callee_79aeaa_001d7078(gt_fpu_from_bits(entry->f_0_u32), gt_fpu_from_bits(entry->f_4), entry->f_8, entry->f_c, value5, value6);
  fvalue2 = GenMulF(GenMulF((float) entry->f_8, GT_LOAD_P(GenObj_sg2_b1_0000a0f8_ptr, object4->f_0)->f_0), fvalue3);
  gen_callee_e7eb5a_001d6ea0(fvalue, value2, fvalue2, GenMulF(fvalue3, GenMulF((float) entry->f_c, ((float *) GT_LOAD_P(GenObj_sg2_b1_0000a0f8_ptr, object4->f_0))[1])), value5, value6);
  return GenAddF(fvalue2, fvalue);
}
