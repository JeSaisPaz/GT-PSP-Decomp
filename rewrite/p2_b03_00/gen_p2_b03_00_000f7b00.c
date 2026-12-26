/* GT PSP EBOOT 0x000f7b00 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f7b00(Arg0Object_e6a9cf *object, Arg1Object_4594b0 *object2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  s32 offset;
  u32 result;
  offset = GT_LOAD_FN(Vcall_000f7b00_1, GT_LOAD_P(Vtable_000f7b00_object, object->ptr_0)->ptr_3c)(object, object2, gt_ptr_from_u32(value3), value4, value5, fvalue6);
  if (offset == 0)
  {
    return;
  }
  result = FUN_002b4864(GT_LOAD_P(s32, object2->ptr_0));
  FUN_0010cc6c(offset + 0x528, result);
  return;
}
