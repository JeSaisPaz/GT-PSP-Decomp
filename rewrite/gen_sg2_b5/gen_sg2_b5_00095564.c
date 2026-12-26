/* GT PSP EBOOT 0x00095564 - leaf helper */
#include "gen_sg2_b5.h"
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

u32 gen_sg2_b5_00095564(GenObj_sg2_b5_arg0_8ff38d *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  u32 result;
  GenObj_sg2_b5_00095564_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b5_00095564_ptr, value->f_c)->f_40_ptr1);
  if ((entry == 0) || ((entry = (void *) GT_LOAD_FN(GenVfn_00095564_1, GT_LOAD_P(GenVt_00095564_ptr, entry->f_0)->f_1c)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7), entry == 0)))
  {
    result = 0;
  }
  else
  {
    result = GT_LOAD_FN(GenVfn_00095564_2, GT_LOAD_P(GenVt_00095564_ptr, entry->f_0)->f_8)(entry, value3);
  }
  return result;
}
