/* GT PSP EBOOT 0x001de210 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001de210(Arg0Object_0a46eb *object)
{
  u8 word;
  s32 offset;
  FUN_00204c20(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b84e0);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b871c);
  GT_STORE_P(object->ptr_1ac , gen_arru8_00570fdc);
  object->u32_1b0 = (object->u32_1b0 & 0xfffffc47) | 0x46;
  GT_STORE_P(object->ptr_1a4 , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_1a8 , gen_arru8_00570fdc);
  object->u32_1c0 = 0;
  object->u32_1d0 = 0xffffffff;
  object->f32_1cc = GenBitsF32((u32) 0x3f800000);
  object->u32_1c4 = 0;
  object->u32_1c8 = 0;
  object->u32_1e0 = 0;
  object->u32_1e4 = 0;
  offset = 3;
  do
  {
    word = offset != 0;
    offset = offset + (-1);
  }
  while (word);
  object->u8_209 = 1;
  object->u8_208 = 1;
  object->u8_20a = 0;
  object->u8_20b = 0;
  thunk_FUN_00257ab8(((void *) object) + 0x20c, gen_arrs32_004f2ed8);
  thunk_FUN_00257ab8(((void *) object) + 0x210, gen_arrs32_004f2ed8);
  thunk_FUN_00257ab8(((void *) object) + 0x214, gen_arrs32_004f2ed8);
  thunk_FUN_00257ab8(((void *) object) + 0x218, gen_arrs32_004f2ed8);
  thunk_FUN_00257ab8(((void *) object) + 0x21c, gen_arrs32_004f2ed8);
  thunk_FUN_00257ab8(((void *) object) + 0x220, gen_arrs32_004f2ed8);
  object->f32_204 = GenBitsF32((u32) 0x3f800000);
  object->u32_224 = 1;
  object->u32_228 = 0;
  object->u32_1e8 = 0;
  object->u32_1ec = 0;
  object->f32_1f0 = GenBitsF32((u32) 0x3f800000);
  object->u32_1f4 = 0;
  object->f32_1f8 = GenBitsF32((u32) 0x3f800000);
  object->f32_1fc = GenBitsF32((u32) 0x3f800000);
  object->u32_200 = 0;
  return;
}
