/* GT PSP EBOOT 0x00114b84 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00114b84(Arg0Object_7ea33b *value)
{
  value->u8_3fc = 1;
  FUN_001222ec(GT_LOAD_P(s32, value->ptr_204));
  value->u32_208 = 0;
  return;
}
