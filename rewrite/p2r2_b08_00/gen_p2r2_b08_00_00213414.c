/* GT PSP EBOOT 0x00213414 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213414(float value_float, float value2_float, float value3_float, float value4_float, Arg4Object_b293d0 *object5, u32 value6)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  u32 value4 = gt_fpu_bits(value4_float);
  object5->u32_c = value4;
  object5->u32_0 = value;
  object5->u32_4 = value2;
  object5->u32_8 = value3;
  FUN_00213104(object5, value6);
  return;
}
