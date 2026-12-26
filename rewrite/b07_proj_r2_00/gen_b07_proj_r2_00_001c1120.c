/* GT PSP EBOOT 0x001c1120 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c1120(Arg0Object_abde7a *value)
{
  u32 word;
  word = 1;
  if ((value->s32_18c < 1) || (value->s32_190 < 1))
  {
    word = 0;
  }
  return word;
}
