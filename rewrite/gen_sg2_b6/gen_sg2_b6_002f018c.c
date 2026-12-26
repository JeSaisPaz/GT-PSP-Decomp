/* GT PSP EBOOT 0x002f018c - leaf helper */
#include "gen_sg2_b6.h"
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

float gen_sg2_b6_002f018c(GenObj_sg2_b6_arg0_ef37bc *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenVt_002f018c_tmp *entry;
  u32 result;
  if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002f018c_1, value->f_4) == 0)
  {
    if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002f018c_1, value->f_8) == 0)
    {
      return gt_fpu_from_bits(0x41000000);
    }
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002f018c_1, value->f_8)->f_0_ptr);
  }
  else
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002f018c_1, value->f_4)->f_0_ptr);
  }
  result = gt_fpu_bits(GT_LOAD_FN(GenVfn_002f018c_1, entry->f_18)((GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002f018c_1, value->f_4) != 0) ? GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002f018c_1, value->f_4) : GT_LOAD_P(GenObj_sg2_b6_GenObjNest_002f018c_1, value->f_8), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10));
  return gt_fpu_from_bits(result);
}
