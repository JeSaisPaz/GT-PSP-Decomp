/* GT PSP EBOOT 0x000955cc - leaf helper */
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

void gen_sg2_b5_000955cc(GenObj_sg2_b5_arg0_6bd639 *value, u32 value2, s32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_sg2_b5_000955cc_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b5_000955cc_ptr, value->f_c)->f_40_ptr1);
  if (((entry == 0) || (value3 == 0)) || ((entry = (void *) GT_LOAD_FN(GenVfn_000955cc_1, GT_LOAD_P(GenVt_000955cc_ptr, entry->f_0)->f_1c)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10), entry == 0)))
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000955cc_2, GT_LOAD_P(GenVt_000955cc_ptr, entry->f_0)->f_c)(entry, value3);
  return;
}
