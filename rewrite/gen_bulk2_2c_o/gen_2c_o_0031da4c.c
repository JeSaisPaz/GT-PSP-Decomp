/* GT PSP EBOOT 0x0031da4c - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031da4c(GenObj_2c_o_arg0_9cb73e *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  (void) value2;
  GenObj_2c_o_0031da4c_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_o_0031da4c_ptr, value->f_2c);
  if ((entry != 0) && (value->f_6c != 0))
  {
    GT_LOAD_FN(GenVfn_0031da4c_1, GT_LOAD_P(GenVt_0031da4c_ptr, entry->f_0)->f_c)(entry, value->f_6c, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6);
    value->f_6c_u32 = 0;
  }
  return;
}
