/* GT PSP EBOOT 0x001ffb64 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001ffb64(Arg0Object_06c8ce *object)
{
  FUN_00272acc(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b7e10);
  object->f32_2c = GenBitsF32((u32) 0x3f800000);
  object->f32_28 = GenBitsF32((u32) 0x3f800000);
  object->f32_24 = GenBitsF32((u32) 0x3f800000);
  object->f32_20 = GenBitsF32((u32) 0x3f800000);
  object->u32_30 = 0xffffffff;
  return;
}
