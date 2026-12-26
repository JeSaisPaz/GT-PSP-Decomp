/* GT PSP EBOOT 0x001caf8c - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001caf8c(float value_float, float value2_float, Arg2Object_8d9149 *value3, u32 value4)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  LocalView_b07_proj_r2_00_001caf8c_tmp *object_ptr;
  object_ptr = FUN_d37e_001ca1f4(gt_u32_from_ptr(value3), value4);
  if (value3->s32_120 == 0)
  {
    object_ptr->u32_14 = value2;
    object_ptr->u32_10 = value;
  }
  else
  {
    object_ptr->u32_14 = value;
    object_ptr->u32_10 = value2;
  }
  return;
}
