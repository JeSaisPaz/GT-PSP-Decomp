/* GT PSP EBOOT 0x000c3734 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000c3734_op(GenObj_rem_arg0_b42623 *object, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  s32 state;
  u32 word;
  if (value2 == 1)
  {
    state = GT_LOAD_FN(GenVfn_000c3734_1, GT_LOAD_P(GenVt_000c3734_object, object->f_0)->f_18)(object, 6, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
    if (state != 0)
    {
      return 6;
    }
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000c3734_object, object->f_0);
  }
  else
  {
    if (value2 != 6)
    {
      return 0xffffffff;
    }
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000c3734_object, object->f_0);
  }
  state = GT_LOAD_FN(GenVfn_000c3734_1, GT_LOAD_P(GenVt_000c3734_object, object->f_0)->f_18)(object, 2, 0, 0, 0, 0, 0.0f, 0.0f);
  word = 2;
  if (state == 0)
  {
    word = 0xffffffff;
  }
  return word;
}
