/* GT PSP EBOOT 0x00167cac - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00167cac(Arg0Object_3bb116 *object)
{
  FUN_001b7804(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b52f8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b5530);
  object->f32_7c = GenBitsF32((u32) 0x43000000);
  object->f32_78 = GenBitsF32((u32) 0x43000000);
  object->u32_74 = 0;
  object->u32_70 = 0;
  object->u32_80 = 0;
  FUN_001b483c(((void *) object) + 0x84, object);
  thunk_FUN_d970_00257ab8(((void *) object) + 0xa0, gen_arrs32_004f2ed8);
  object->u32_e4 = object->u32_e4 & 0xfffffe00;
  object->f32_c8 = GenBitsF32((u32) 0x3f800000);
  GT_STORE_P(object->ptr_cc , gen_arru8_00570fdc);
  object->f32_d8 = GenBitsF32((u32) 0x3f000000);
  object->f32_dc = GenBitsF32((u32) 0xc1b40000);
  object->u32_e0 = 0xfd414000;
  object->f32_a4 = GenBitsF32((u32) 0x3f000000);
  object->f32_a8 = GenBitsF32((u32) 0x3f000000);
  object->u32_ac = 0;
  object->u32_b0 = 0;
  object->f32_b4 = GenBitsF32((u32) 0x3f800000);
  object->f32_b8 = GenBitsF32((u32) 0x3f800000);
  object->u32_bc = 0;
  object->u32_c0 = 0;
  object->u32_c4 = 0;
  object->u32_d0 = 0;
  object->f32_d4 = GenBitsF32((u32) 0x3f000000);
  return;
}
