/* GT PSP EBOOT 0x000a564c - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000a564c_op(GenObj_rem_arg0_dbbed7 *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  u32 result;
  GenObj_rem_000a564c_ptr *entry;
  result = 0;
  entry = GT_LOAD_P(GenObj_rem_000a564c_ptr, value->f_8);
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_000a564c_1, GT_LOAD_P(GenVt_000a564c_ptr, entry->f_0)->f_20)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6);
  }
  return result;
}
