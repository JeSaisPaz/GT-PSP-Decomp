/* GT PSP EBOOT 0x001d5d2c - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d5d2c(Arg0Object_c555a2 *object, u32 value2)
{
  u32 word;
  u32 value;
  u32 result;
  result = 0;
  word = object->s32_60;
  if ((word & 0x80000) == 0)
  {
    result = FUN_001d5b90(object, value2);
    word = object->s32_60;
  }
  value = 1;
  if ((word & 0x40000) != 0)
  {
    GT_LOAD_FN(Vcall_001d5d2c_1, GT_LOAD_P(Vtable_001d5d2c_object, object->ptr_0)->ptr_1c4)(object, 1);
    value = result;
  }
  return value;
}
