/* GT PSP EBOOT 0x00121c2c - leaf helper */
#include "b04_course_02.h"
float gen_b04_course_02_00121c2c(Arg0Object_d5c446 *value, u32 value2)
{
  s32 offset;
  offset = FUN_0031d590((*((s32 *) ((((u8 *) GT_LOAD_P(void, value->voidptr_4)) + (value->s32_c * 0x268)) + 0x60))) + 4, value2);
  return GenMulF((float) (offset + (-0x80)), 0.0078125f);
}
