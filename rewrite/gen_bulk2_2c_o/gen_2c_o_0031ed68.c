/* GT PSP EBOOT 0x0031ed68 - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031ed68(GenObj_2c_o_arg0_4c0828 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_2c_o_0031ed68_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_o_0031ed68_ptr, value->f_4);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0031ed68_1, GT_LOAD_P(GenVt_0031ed68_ptr, entry->f_0)->f_c)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
