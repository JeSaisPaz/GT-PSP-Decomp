/* GT PSP EBOOT 0x001f3d1c - leaf helper */
#include "b07_proj_03.h"
s32 gen_b07_proj_03_001f3d1c(Arg0Object_b42fca *value, s32 value2)
{
  return (value->s32_a8 + (value2 * 0x40)) + 0x20;
}
