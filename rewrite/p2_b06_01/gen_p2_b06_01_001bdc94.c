/* GT PSP EBOOT 0x001bdc94 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bdc94(VtableObject_p2_b06_01_004c6380 *object)
{
  FUN_0020bdd8(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6380);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c654c);
  object->u32_78 = 0;
  object->u32_d0 = 0;
  object->u32_8c = 0;
  object->u32_84 = 0;
  object->u32_88 = 0;
  object->u32_9c = 0;
  object->u32_94 = 0;
  object->u32_98 = 0;
  object->u32_80 = 0;
  object->f32_a0 = GenBitsF32((u32) 0x3f800000);
  object->u32_90 = 0;
  object->u32_bc = 0;
  object->u32_b4 = 0;
  object->u32_b8 = 0;
  object->u32_b0 = 0;
  object->f32_c0 = GenBitsF32((u32) 0x3f800000);
  object->f32_c4 = GenBitsF32((u32) 0x3e99999a);
  object->u8_cb = 1;
  object->u8_c8 = 0;
  object->u8_c9 = 0;
  object->u8_ca = 0;
  object->u32_cc = 0;
  object->f32_dc = GenBitsF32((u32) 0xbf800000);
  object->u32_d4 = 0;
  object->f32_d8 = GenBitsF32((u32) 0xbf800000);
  return;
}
