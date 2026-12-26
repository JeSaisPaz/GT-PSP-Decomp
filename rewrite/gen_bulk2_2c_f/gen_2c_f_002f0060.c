/* GT PSP EBOOT 0x002f0060 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f0060(GenObj_2c_f_arg0_081357 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_2c_f_002f0060_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_f_002f0060_ptr, value->f_8);
  if (entry == 0)
  {
    value->f_4 = value2;
    return;
  }
  GT_LOAD_FN(GenVfn_002f0060_1, GT_LOAD_P(GenVt_002f0060_ptr, entry->f_0)->f_30)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
