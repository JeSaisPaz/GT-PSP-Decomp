/* GT PSP EBOOT 0x000f7dc0 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f7dc0(Arg0Object_f27798 *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9)
{
  LocalView_p2_b03_00_000f7dc0_tmp *object_ptr;
  object_ptr = (void *) GT_LOAD_FN(Vcall_000f7dc0_1, GT_LOAD_P(Vtable_000f7dc0_object, object->ptr_0)->ptr_34)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, value8, fvalue9);
  if ((object_ptr == 0) || (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f7dc0_1, object_ptr->ptr_4)->s32_2c != 0))
  {
    return;
  }
  FUN_0010240c(((void *) object_ptr) + 0x34, value2, value3);
  return;
}
