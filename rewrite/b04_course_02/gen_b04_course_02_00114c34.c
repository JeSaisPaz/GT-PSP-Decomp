/* GT PSP EBOOT 0x00114c34 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00114c34(Arg0Object_953d59 *value)
{
  FUN_00114bb8(value);
  FUN_00122384(((void *) value) + 0x3cc, 0.0f);
  value->f32_3f8 = GenBitsF32((u32) 0x3f800000);
  value->u8_3fc = 1;
  FUN_001222ec(GT_LOAD_P(s32, value->ptr_204));
  value->u32_208 = 0;
  return;
}
