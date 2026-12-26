/* GT PSP EBOOT 0x003d71f0 - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d71f0(GenObj_3d_a_arg0_4e6d3b *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  GenObj_3d_a_003d71f0_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_a_003d71f0_ptr, value->f_c);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003d71f0_1, GT_LOAD_P(GenVt_003d71f0_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
