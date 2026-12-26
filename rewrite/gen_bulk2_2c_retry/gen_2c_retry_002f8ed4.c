/* GT PSP EBOOT 0x002f8ed4 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002f8ed4(float fvalue, float fvalue2, float fvalue3, float fvalue4, GenObj_2c_retry_arg4_6d9227 *object5)
{
  GenObj_2c_retry_002f8ed4_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_retry_002f8ed4_ptr, object5->f_0);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_002f8ed4_1, GT_LOAD_P(GenVt_002f8ed4_ptr, entry->f_0)->f_34)(entry, (s32) GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object5->f_c)), GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object5->f_14)), fvalue)), (s32) GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object5->f_10)), GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object5->f_18)), fvalue2)), (s32) GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object5->f_14)), fvalue3), (s32) GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object5->f_18)), fvalue4), fvalue, fvalue2, fvalue3, fvalue4);
  return;
}
