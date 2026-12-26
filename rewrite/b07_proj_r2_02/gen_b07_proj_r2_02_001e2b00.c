/* GT PSP EBOOT 0x001e2b00 - leaf helper */
#include "b07_proj_r2_02.h"
s32 gen_b07_proj_r2_02_001e2b00(Arg0Object_6789d2 *value)
{
  value = (Arg0Object_6789d2 *) (((u8 *) (((void *) value) + (value->s32_180 * 0xc))) + 0x160);
  return (value->s32_c - value->s32_8) >> 2;
}
