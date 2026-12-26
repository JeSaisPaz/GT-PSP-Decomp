/* GT PSP EBOOT 0x0044cccc - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_0044cccc(GenObj_r8u_sample_arg0_f0271a *object, u32 value2, u32 value3, float fvalue4)
{
  s32 offset;
  GenObj_r8u_sample_0044cccc_ptr *entry;
  entry = GT_LOAD_P(GenObj_r8u_sample_0044cccc_ptr, object->f_4);
  GT_STORE_P(object->f_0 , gen_tbl_004d68f8);
  if ((entry == 0) || ((offset = entry->f_4, entry->f_4 = offset + (-1), (offset + (-1)) != 0)))
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0044cccc_1, GT_LOAD_P(GenVt_0044cccc_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
  return;
}
