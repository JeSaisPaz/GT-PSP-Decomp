/* GT PSP EBOOT 0x00105c84 - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_00105c84(Arg0Object_315c50 *value, float fvalue2, float fvalue3, float fvalue4)
{
  s32 offset;
  offset = FUN_1ad3_00105b60(value, fvalue2, fvalue3, fvalue4);
  return ((u32) (offset - value->s32_34)) >> 4;
}
