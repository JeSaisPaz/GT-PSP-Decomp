/* GT PSP EBOOT 0x001d444c - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d444c(float value_float, Arg1Object_324fa7 *object2, u32 value3, u32 value4)
{
  s32 value = (s32) gt_fpu_bits(value_float);
  if (((s8) object2->s32_8c) == '\0')
  {
    object2->s32_88 = value;
  }
  else
  {
    object2->s32_84 = value;
  }
  return GT_LOAD_FN(Vcall_001d444c_1, GT_LOAD_P(Vtable_001d444c_object2, object2->ptr_0)->ptr_198)(object2, value3, value4);
}
