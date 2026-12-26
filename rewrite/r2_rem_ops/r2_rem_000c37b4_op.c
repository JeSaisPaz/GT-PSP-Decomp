/* GT PSP EBOOT 0x000c37b4 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000c37b4_op(GenObj_rem_arg0_bbf830 *object, s32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  s32 state;
  u32 word;
  if (value2 == 2)
  {
    state = GT_LOAD_FN(GenVfn_000c37b4_1, GT_LOAD_P(GenVt_000c37b4_object, object->f_0)->f_18)(object, 6, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
    if (state != 0)
    {
      return 6;
    }
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000c37b4_object, object->f_0);
  }
  else
  {
    if (value2 != 6)
    {
      return 0xffffffff;
    }
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000c37b4_object, object->f_0);
  }
  state = GT_LOAD_FN(GenVfn_000c37b4_1, GT_LOAD_P(GenVt_000c37b4_object, object->f_0)->f_18)(object, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  word = 1;
  if (state == 0)
  {
    word = 0xffffffff;
  }
  return word;
}
