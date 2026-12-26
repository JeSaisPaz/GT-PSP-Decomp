/* GT PSP EBOOT 0x001d9c94 - leaf helper */
#include "b07_proj_r2_01.h"
s32 gen_b07_proj_r2_01_001d9c94(Arg0Object_11212e *value)
{
  value = (Arg0Object_11212e *) (((u8 *) (((void *) value) + (((value->s32_140 << 0x18) >> 0x1f) * (-0xc)))) + 0xe0);
  return (value->s32_10 - value->s32_c) >> 3;
}
