/* GT PSP EBOOT 0x001f1230 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f1230(Arg0Object_22c0c9 *value)
{
  LocalView_b07_proj_03_001f1230_tmp *object_ptr;
  u32 word;
  object_ptr = FUN_002f6a04();
  value->s16_12 = (s16) object_ptr->u32_18;
  word = object_ptr->u32_1c;
  value->f32_1c = GenBitsF32((u32) 0x3f800000);
  value->s16_14 = (s16) word;
  value->f32_18 = GenBitsF32((u32) 0x3f800000);
  return 1;
}
