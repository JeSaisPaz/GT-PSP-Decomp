/* GT PSP EBOOT 0x001f2128 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f2128(VtableObject_b07_proj_03_004c3e40 *object)
{
  FUN_0020bdd8(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c3e40);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c400c);
  object->f32_80 = GenBitsF32((u32) 0x3f800000);
  object->f32_88 = GenBitsF32((u32) 0x40000000);
  object->u32_9c = 0;
  object->u32_78 = 0;
  object->u32_7c = 0;
  object->u32_84 = 0;
  object->u32_8c = 0;
  object->u32_90 = 0;
  object->u32_94 = 0;
  object->u8_98 = 0;
  object->u8_99 = 0;
  return;
}
