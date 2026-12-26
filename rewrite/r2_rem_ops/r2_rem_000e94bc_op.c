/* GT PSP EBOOT 0x000e94bc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e94bc_op(GenObj_rem_arg0_d9727d *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  (void) value2;
  GenFrame_000e94bc frame;
  GenObj_rem_000e94bc_ptr *entry;
  s32 state;
  u64 result;
  state = object->f_548;
  if (state != (-1))
  {
    frame.f_1c = 1;
    frame.f_20 = 0;
    result = GT_LOAD_FN(GenVfn_000e94bc_1, GT_LOAD_P(GenVt_000e94bc_object, object->f_0)->f_18)(object, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6);
    if (object->f_4c8 == 0)
    {
      object->f_4d8 = result;
      object->f_4c4 = 0;
      object->f_4c8 = 3;
      entry = GT_LOAD_P(GenObj_rem_000e94bc_ptr, object->f_538);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_rem_000e94bc_ptr, object->f_538);
    }
    GT_LOAD_FN(GenVfn_000e94bc_2, GT_LOAD_P(GenVt_000e94bc_ptr, entry->f_0)->f_f4)(entry, 2, state, 6, &frame.f_20, 8);
  }
  return;
}
