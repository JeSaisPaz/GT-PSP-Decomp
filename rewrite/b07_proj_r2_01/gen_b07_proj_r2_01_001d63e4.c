/* GT PSP EBOOT 0x001d63e4 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d63e4(u32 value, Arg1Object_e5d1d9 *object2, s32 value3)
{
  s32 offset;
  u32 result;
  FnPtr_001d63e4_ptr word;
  word = GT_LOAD_FN(FnPtr_001d63e4_ptr, GT_LOAD_P(Vtable_001d63e4_object2, object2->ptr_0)->ptr_1d0);
  if (((s8) object2->u8_8c) != '\0')
  {
    offset = GT_LOAD_FN(Vcall_001d63e4_1, GT_LOAD_P(Vtable_001d63e4_object2, object2->ptr_0)->ptr_1c8)(object2);
    value3 = (offset - value3) + (-1);
  }
  result = (*word)(object2, value3);
  FUN_001d35d8(value, result);
  return value;
}
