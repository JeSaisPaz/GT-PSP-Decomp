/* GT PSP EBOOT 0x001d62ec - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d62ec(u32 value, Arg1Object_51df2c *object2, s32 value3)
{
  s32 offset;
  u32 result;
  FnPtr_001d62ec_ptr word;
  word = GT_LOAD_FN(FnPtr_001d62ec_ptr, GT_LOAD_P(Vtable_001d62ec_object2, object2->ptr_0)->ptr_1d0);
  if (((s8) object2->u8_8c) != '\0')
  {
    offset = GT_LOAD_FN(Vcall_001d62ec_1, GT_LOAD_P(Vtable_001d62ec_object2, object2->ptr_0)->ptr_1c8)(object2);
    value3 = (offset - value3) + (-1);
  }
  result = (*word)(object2, value3);
  FUN_001d3640(value, result);
  return value;
}
