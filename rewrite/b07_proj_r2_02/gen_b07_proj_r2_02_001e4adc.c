/* GT PSP EBOOT 0x001e4adc - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e4adc(Arg0Object_f867bd *object)
{
  LocalView_b07_proj_r2_02_001e4adc_ptr *object_ptr;
  s32 offset;
  FUN_00196930(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c53b0);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c5608);
  object->f32_134 = GenBitsF32((u32) 0x3e4ccccd);
  object->u32_150 = (object->u32_150 & 0xffffffe1) | 1;
  object->u32_130 = 1;
  object->f32_13c = GenBitsF32((u32) 0x3f800000);
  object->f32_144 = GenBitsF32((u32) 0x3f000000);
  object->u32_12c = 1;
  object->f32_138 = GenBitsF32((u32) 0x3f800000);
  object->f32_140 = GenBitsF32((u32) 0x3f000000);
  object->u32_148 = 0;
  object->u32_14c = 0;
  object->u32_154 = 0;
  object->u32_158 = 0;
  thunk_FUN_b4f1_00165188(((void *) object) + 0x15c, gen_arrs32_004f2ed8);
  object->f32_164 = GenBitsF32((u32) 0x41800000);
  object_ptr = ((void *) object) + 0x168;
  offset = 2;
  object->f32_160 = GenBitsF32((u32) 0x41800000);
  do
  {
    offset = offset + (-1);
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    object_ptr = ((void *) object_ptr) + 0xc;
  }
  while (offset != 0);
  object->u32_180 = 0;
  FUN_00272aa0(((void *) object) + 0x184);
  FUN_00272aa0(((void *) object) + 0x188);
  FUN_00272aa0(((void *) object) + 0x18c);
  thunk_FUN_b4f1_00165188((Arg0Object_f867bd *) (((u8 *) object) + 400), gen_arrs32_004f2ed8);
  object->u32_1d4 = 0xffffffff;
  GT_STORE_P(object->ptr_1e0 , gen_arru8_00570fdc);
  object->u32_e0 = object->u32_e0 & 0xfeffffff;
  object->u32_194 = 0;
  object->u32_198 = 0;
  object->u32_19c = 0xffffffff;
  object->u32_1a0 = 0xffffffff;
  object->u32_1a4 = 0xffffffff;
  object->u32_1a8 = 0xffffffff;
  object->u32_1ac = 0xffffffff;
  object->u32_1b0 = 0xffffffff;
  object->u32_1b8 = 0;
  object->u32_1bc = 0xffffffff;
  object->u32_1c0 = 0;
  object->u32_1c4 = 0xffffffff;
  object->u32_1c8 = 0;
  object->u32_1cc = 0xffffffff;
  object->u32_1d0 = 0;
  object->u32_1d8 = 0;
  object->u8_1dc = 0;
  FUN_70d5_001649c8(object, 1);
  return;
}
