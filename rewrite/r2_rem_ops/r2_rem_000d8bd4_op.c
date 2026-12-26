/* GT PSP EBOOT 0x000d8bd4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d8bd4_op(u32 value, s32 value2, s32 value3, s32 value4, GenObj_rem_arg4_bb0c4d *value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 state;
  GenObj_rem_000d8bd4_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000d8bd4_ptr, value5->f_134);
  if (entry == 0)
  {
    return;
  }
  if (value2 == (-1))
  {
    GT_LOAD_FN(GenVfn_000d8bd4_1, GT_LOAD_P(GenVt_000d8bd4_ptr, entry->f_0)->f_1c)(gt_ptr_from_u32(*((u32 *) (((void *) value5) + 0x134))), gt_ptr_from_u32(value), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    return;
  }
  if (value3 == 0)
  {
    GT_LOAD_FN(GenVfn_000d8bd4_2, GT_LOAD_P(GenVt_000d8bd4_ptr, entry->f_0)->f_24)(entry, value, value2, value4 != 0, value5, gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    return;
  }
  state = gen_callee_0b7194_000d890c(value5, value, value2, value4 != 0);
  if (state == 0)
  {
    GT_LOAD_FN(GenVfn_000d8bd4_2, GT_LOAD_P(GenVt_000d8bd4_ptr, entry->f_0)->f_20)(entry, value, value2, value3, gt_ptr_from_u32(value4), 0, 0.0f, 0.0f, 0.0f, 0.0f);
    return;
  }
  gen_callee_efe939_000d34dc(value5, value, value2, 0, value4);
  return;
}
