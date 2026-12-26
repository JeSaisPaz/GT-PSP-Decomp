/* GT PSP EBOOT 0x000f7bb0 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f7bb0(Arg0Object_73a92c *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  s32 offset;
  offset = GT_LOAD_FN(Vcall_000f7bb0_1, GT_LOAD_P(Vtable_000f7bb0_object, object->ptr_0)->ptr_30)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  if (offset == 0)
  {
    return;
  }
  FUN_0015d374(offset + 0x540, value2);
  return;
}
