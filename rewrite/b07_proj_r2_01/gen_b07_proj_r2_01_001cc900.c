/* GT PSP EBOOT 0x001cc900 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001cc900(Arg0Object_865d63 *object)
{
  LocalView_b07_proj_r2_01_001cc900_ptr *object_ptr;
  s32 offset;
  FUN_00190fd4(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c5d60);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c5fb8);
  object->f32_134 = GenBitsF32((u32) 0x3e4ccccd);
  object->f32_140 = GenBitsF32((u32) 0x3f000000);
  object->u32_14c = (object->u32_14c & 0xffffff81) | 1;
  GT_STORE_P(object->ptr_150 , gen_arru8_00570fdc);
  object->u32_130 = 1;
  object->f32_13c = GenBitsF32((u32) 0x3f800000);
  object->u32_12c = 1;
  object->f32_138 = GenBitsF32((u32) 0x3f800000);
  object->u32_144 = 0;
  object->u32_148 = 0;
  thunk_FUN_b4f1_00165188(((void *) object) + 0x154, gen_arrs32_004f2ed8);
  object->f32_15c = GenBitsF32((u32) 0x41800000);
  object_ptr = ((void *) object) + 0x160;
  offset = 2;
  object->f32_158 = GenBitsF32((u32) 0x41800000);
  do
  {
    offset = offset + (-1);
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    object_ptr = ((void *) object_ptr) + 0xc;
  }
  while (offset != 0);
  object->u32_178 = 0;
  FUN_00272aa0(((void *) object) + 0x17c);
  FUN_00272aa0(((void *) object) + 0x180);
  FUN_00272aa0(((void *) object) + 0x184);
  thunk_FUN_b4f1_00165188((Arg0Object_865d63 *) (((u8 *) object) + 392), gen_arrs32_004f2ed8);
  object->u32_1bc = 0xffffffff;
  object->u32_e0 = object->u32_e0 & 0xfeffffff;
  object->u32_18c = 0;
  object->u32_190 = 0;
  object->u32_194 = 0;
  object->u32_198 = 0;
  object->u32_19c = 0xffffffff;
  object->u32_1a0 = 0xffffffff;
  object->u32_1a4 = 0xffffffff;
  object->u32_1a8 = 0xffffffff;
  object->u32_1b0 = 0;
  object->u32_1b4 = 0xffffffff;
  object->u32_1b8 = 0;
  object->u32_1c0 = 0;
  object->u8_1c4 = 0;
  FUN_70d5_001649c8(object, 1, 0);
  return;
}
