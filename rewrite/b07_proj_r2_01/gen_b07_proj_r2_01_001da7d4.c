/* GT PSP EBOOT 0x001da7d4 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001da7d4(Arg0Object_1f6e53 *object)
{
  u8 *object_bytes = (u8 *) object;
  LocalView_b07_proj_r2_01_001da7d4_ptr *object_ptr;
  s32 offset;
  FUN_00167df8(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b8738);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b8970);
  object_ptr = ((void *) object) + 0xec;
  offset = 1;
  object->u32_e8 = gen_data_00488c04;
  do
  {
    offset = offset + (-1);
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    object_ptr = ((void *) object_ptr) + 0xc;
  }
  while (offset != (-1));
  object_ptr = ((void *) object) + 0x104;
  offset = 1;
  do
  {
    offset = offset + (-1);
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    object_ptr = ((void *) object_ptr) + 0xc;
  }
  while (offset != (-1));
  object_ptr = ((void *) object) + 0x11c;
  offset = 1;
  do
  {
    offset = offset + (-1);
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    object_ptr = ((void *) object_ptr) + 0xc;
  }
  while (offset != (-1));
  GT_STORE_P(object->ptr_134 , gen_arru8_00570fdc);
  FUN_001e0bb8((Arg0Object_1f6e53 *) (object_bytes + 312));
  FUN_001e0bb8((Arg0Object_1f6e53 *) (object_bytes + 316));
  object->u32_140 = (object->u32_140 & 0xffffe003) | 3;
  object->u32_144 = 0;
  object->f32_150 = GenBitsF32((u32) 0x3f800000);
  object->u32_160 = 0xffffffff;
  object->f32_154 = GenBitsF32((u32) 0x3f800000);
  object->f32_158 = GenBitsF32((u32) 0x3f800000);
  object->f32_15c = GenBitsF32((u32) 0x3f800000);
  object->u32_170 = 0;
  object->u32_180 = 0xffffffff;
  object->u32_174 = 0;
  object->u32_178 = 0;
  object->f32_17c = GenBitsF32((u32) 0x3f800000);
  object->u32_190 = 0;
  object->u32_1a0 = 0xffffffff;
  object->f32_19c = GenBitsF32((u32) 0x3f800000);
  object->u32_194 = 0;
  object->u32_198 = 0;
  object->u32_1b8 = 0;
  object->u32_1b0 = 0;
  object->u32_1bc = 0;
  object->u32_1b4 = 0;
  return;
}
