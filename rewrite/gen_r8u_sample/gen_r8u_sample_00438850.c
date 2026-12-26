/* GT PSP EBOOT 0x00438850 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_00438850(GenObj_r8u_sample_arg0_a50bf6 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_r8u_sample_00438850_ptr *entry;
  entry = GT_LOAD_P(GenObj_r8u_sample_00438850_ptr, value->f_c);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00438850_1, GT_LOAD_P(GenVt_00438850_ptr, entry->f_0)->f_0)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6, fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
