/* GT PSP EBOOT 0x001ebc90 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001ebc90(Arg0Object_4049d1 *object)
{
  s32 offset;
  FUN_001de0d0(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004bb080);
  GT_STORE_P(object->ptr_38 , gen_tbl_004bb2bc);
  object->f32_234 = GenBitsF32((u32) 0x40000000);
  object->u32_22c = 1;
  GT_STORE_P(object->ptr_23c , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_238 , gen_arru8_00570fdc);
  object->u32_230 = 0;
  thunk_FUN_d970_00257ab8(((void *) object) + 0x240, gen_arrs32_004f2ed8);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x244, gen_arrs32_004f2ed8);
  object->f32_254 = GenBitsF32((u32) 0x3f800000);
  object->f32_258 = GenBitsF32((u32) 0xbf800000);
  object->u32_248 = 0;
  object->f32_24c = GenBitsF32((u32) 0x3f800000);
  object->u32_250 = 0;
  object->u32_25c = 0;
  object->u8_260 = 0;
  object->u8_261 = 0;
  object->u8_262 = 0;
  for (offset = 0xff; offset != 0; offset = offset + (-1))
  {
  }

  object->u32_264 = 0;
  object->u8_a68 = 0;
  object->u32_e68 = 0;
  object->u32_e6c = 0;
  return;
}
