/* GT PSP EBOOT 0x00116a34 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00116a34(Arg0Object_2051e1 *value)
{
  value->f32_14 = GenBitsF32((u32) 0x40400000);
  value->f32_18 = GenBitsF32((u32) 0x41c80000);
  value->f32_c0 = GenBitsF32((u32) 0x3da3d70a);
  value->f32_c = GenBitsF32((u32) 0);
  value->f32_10 = GenBitsF32((u32) 0);
  value->f32_1c = GenBitsF32((u32) 0);
  value->f32_20 = GenBitsF32((u32) 0);
  value->f32_24 = GenBitsF32((u32) 0);
  value->f32_c4 = GenBitsF32((u32) 0);
  value->u8_29 = 0;
  value->f32_d0 = GenBitsF32((u32) 0);
  value->f32_c8 = GenBitsF32((u32) 0);
  value->f32_cc = GenBitsF32((u32) 0);
  value->f32_d4 = GenBitsF32((u32) 0);
  value->f32_d8 = GenBitsF32((u32) 0);
  value->f32_dc = GenBitsF32((u32) 0);
  value->f32_e0 = GenBitsF32((u32) 0x3f800000);
  value->f32_e4 = GenBitsF32((u32) 0);
  value->f32_ec = GenBitsF32((u32) 0);
  value->f32_e8 = GenBitsF32((u32) 0);
  FUN_00122384(((void *) value) + 0x2c, 0.0f);
  FUN_00122384(((void *) value) + 0x58, 0.0f);
  FUN_00122384(((void *) value) + 0x84, 0.0f);
  value->f32_b0 = GenBitsF32((u32) 0);
  value->f32_bc = GenBitsF32((u32) 0);
  value->f32_b4 = GenBitsF32((u32) 0);
  value->f32_b8 = GenBitsF32((u32) 0);
  value->u8_28 = 1;
  return;
}
