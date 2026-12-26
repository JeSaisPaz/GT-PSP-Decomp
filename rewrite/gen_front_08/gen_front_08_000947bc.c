/* GT PSP EBOOT 0x000947bc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000947bc(GenObj_front_08_arg0_6d89ba *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_front_08_000947bc_ptr *entry;
  entry = GT_LOAD_P(GenObj_front_08_000947bc_ptr, value->f_40);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000947bc_1, GT_LOAD_P(GenVt_000947bc_ptr, entry->f_0)->f_28)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
