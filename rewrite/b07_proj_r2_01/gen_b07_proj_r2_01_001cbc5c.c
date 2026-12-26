/* GT PSP EBOOT 0x001cbc5c - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001cbc5c(Arg0Object_8d9149 *value, u32 value2)
{
  LocalView_b07_proj_r2_01_001cbc5c_tmp *object_ptr;
  float value_f;
  object_ptr = FUN_91c7_001cafe8(value, value2);
  if (value->s32_120 == 0)
  {
    value_f = GenBitsF32((u32) object_ptr->u32_1c);
  }
  else
  {
    value_f = GenBitsF32((u32) object_ptr->u32_18);
  }
  return value_f;
}
