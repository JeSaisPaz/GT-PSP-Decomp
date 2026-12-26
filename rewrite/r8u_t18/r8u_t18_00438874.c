/* GT PSP EBOOT 0x00438874 - leaf helper */
#include "r8u_t18.h"

void r8u_t18_00438874(GenObj_t18_arg0_8719ac *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  GenObj_t18_00438874_ptr *entry;
  entry = GT_LOAD_P(GenObj_t18_00438874_ptr, value->f_c);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00438874_1, GT_LOAD_P(GenVt_00438874_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
