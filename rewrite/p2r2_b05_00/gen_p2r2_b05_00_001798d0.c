/* GT PSP EBOOT 0x001798d0 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_001798d0(Arg0Object_80a628 *object)
{
  FUN_00272acc(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b4e48);
  object->f32_14 = GenBitsF32((u32) 0x3f800000);
  object->f32_34 = GenBitsF32((u32) 0x3f800000);
  object->u32_20 = 0;
  object->u32_2c = 0;
  object->u32_18 = 0;
  object->f32_24 = GenBitsF32((u32) 0x3f800000);
  object->u32_30 = 0;
  object->u32_1c = 0;
  object->u32_28 = 0;
  return;
}
