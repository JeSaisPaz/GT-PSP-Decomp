/* GT PSP EBOOT 0x000f80d4 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f80d4(Arg0Object_4b8790 *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, u32 value7)
{
  LocalView_p2_b03_00_000f80d4_tmp *object_ptr;
  s32 state;
  object_ptr = (void *) GT_LOAD_FN(Vcall_000f80d4_1, GT_LOAD_P(Vtable_000f80d4_object, object->ptr_0)->ptr_34)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, value7);
  if (((object_ptr == 0) || (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f80d4_1, object_ptr->ptr_4)->s32_2c != 0)) || ((state = FUN_00102398(((void *) object_ptr) + 0x34), state == 0)))
  {
    return;
  }
  FUN_00102498(((void *) object_ptr) + 0x34);
  return;
}
