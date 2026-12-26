/* GT PSP EBOOT 0x001e0b34 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e0b34(Arg0Object_74ce9d *object, u32 value2)
{
  FUN_001fa2f8(object, value2);
  object->f32_1c = GenBitsF32((u32) 0x3f800000);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cb8b0);
  object->u16_12 = 0;
  object->u16_14 = 0;
  object->f32_18 = GenBitsF32((u32) 0x3f800000);
  return;
}
