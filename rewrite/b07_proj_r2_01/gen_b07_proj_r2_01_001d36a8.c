/* GT PSP EBOOT 0x001d36a8 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d36a8(Arg0Object_f3ca48 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cb440);
  object->f32_14 = GenBitsF32((u32) 0x3f800000);
  object->u32_1c = 0;
  object->u32_4 = 0;
  object->u32_8 = 0;
  object->u32_c = 0;
  object->u32_10 = 0;
  object->u32_18 = 0;
  return;
}
