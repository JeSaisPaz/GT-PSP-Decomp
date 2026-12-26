/* GT PSP EBOOT 0x000f55a8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f55a8(Arg0Object_8897ee *value, Arg1Object_5f5451 *value2, Arg2Object_4c96f0 *object3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  s32 state;
  u32 result;
  LocalView_p2_b03_00_000f55a8_tmp3 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f55a8_tmp3, value->ptr_8);
  result = value2->u32_4;
  state = GT_LOAD_FN(Vcall_000f55a8_1, GT_LOAD_P(Vtable_000f55a8_object3, object3->ptr_0)->ptr_28)(object3, value2, object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  if (state == 0)
  {
    return;
  }
  object_ptr->s32_c = state;
  FUN_002eddc8(result, object_ptr, 0x90);
  return;
}
