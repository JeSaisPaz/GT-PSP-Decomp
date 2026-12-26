/* GT PSP EBOOT 0x001d5e8c - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d5e8c(Arg0Object_b85e08 *object, s32 value2, u32 value3)
{
  s32 offset;
  u32 result;
  FnPtr_001d5e8c_ptr word;
  word = GT_LOAD_FN(FnPtr_001d5e8c_ptr, GT_LOAD_P(Vtable_001d5e8c_object, object->ptr_0)->ptr_1d4);
  if (((s8) object->u8_8c) != '\0')
  {
    offset = GT_LOAD_FN(Vcall_001d5e8c_1, GT_LOAD_P(Vtable_001d5e8c_object, object->ptr_0)->ptr_1c8)(object);
    value2 = (offset - value2) + (-1);
  }
  result = (*word)(object, value2);
  FUN_001d32d0(result, value3);
  return;
}
