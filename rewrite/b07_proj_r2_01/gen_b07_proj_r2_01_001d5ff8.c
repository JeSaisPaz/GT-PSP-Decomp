/* GT PSP EBOOT 0x001d5ff8 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d5ff8(Arg0Object_ac54e4 *object, s32 value2, void *value3)
{
  s32 offset;
  u32 result;
  FnPtr_001d5ff8_ptr word;
  word = GT_LOAD_FN(FnPtr_001d5ff8_ptr, GT_LOAD_P(Vtable_001d5ff8_object, object->ptr_0)->ptr_1d4);
  if (((s8) object->u8_8c) != '\0')
  {
    offset = GT_LOAD_FN(Vcall_001d5ff8_1, GT_LOAD_P(Vtable_001d5ff8_object, object->ptr_0)->ptr_1c8)(object);
    value2 = (offset - value2) + (-1);
  }
  result = (*word)(object, value2);
  return FUN_001d3530(result, value3);
}
