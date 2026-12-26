/* GT PSP EBOOT 0x0031ed8c - leaf helper */
#include "gen_bulk2_2c_o.h"

void *gen_2c_o_0031ed8c(GenObj_2c_o_arg0_7c7423 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_2c_o_0031ed8c_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_o_0031ed8c_ptr, value->f_4);
  if (entry == 0)
  {
    return gen_callee_0031da30();
  }
  return GT_LOAD_FN(GenVfn_0031ed8c_1, GT_LOAD_P(GenVt_0031ed8c_ptr, entry->f_0)->f_10)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
