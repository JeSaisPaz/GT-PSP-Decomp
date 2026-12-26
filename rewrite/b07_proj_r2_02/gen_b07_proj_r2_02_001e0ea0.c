/* GT PSP EBOOT 0x001e0ea0 - leaf helper */
#include "b07_proj_r2_02.h"
#include "../include/gt_div.h"
s32 gen_b07_proj_r2_02_001e0ea0(Arg0Object_22443f *value)
{
  s32 word;
  word = -1;
  if (((-1) < value->s32_19c) && (0 < value->s32_158))
  {
    word = gt_sdiv(value->s32_19c, value->s32_158);
  }
  return word;
}
