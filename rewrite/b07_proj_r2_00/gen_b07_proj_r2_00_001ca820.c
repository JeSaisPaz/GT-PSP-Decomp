/* GT PSP EBOOT 0x001ca820 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001ca820(Arg0Object_000e6c *value, s32 value2)
{
  s32 offset;
  u32 result;
  u32 word;
  result = value->u32_198;
  offset = FUN_014b_001ca03c(value, result);
  if (offset == 0)
  {
    word = value->u32_14c;
  }
  else
    if (value->s32_1a0 < 0)
  {
    FUN_2d65_001ca694(value, result, 0);
    word = value->u32_14c;
  }
  else
  {
    word = value->u32_14c;
  }
  value->s32_198 = value2;
  if ((word & 4) == 0)
  {
    offset = FUN_192f_001ca0f8(value);
    if (value2 < 0)
    {
      if (offset < 1)
      {
        result = value->u32_198;
        goto label_1;
      }
      value->u32_198 = 0;
    }
    else
    {
      if (value2 < offset)
      {
        result = value->u32_198;
        goto label_1;
      }
      value->s32_198 = offset + (-1);
    }
  }
  result = value->u32_198;
  label_1:
  value->u32_1c0 = 1;

  offset = FUN_014b_001ca03c(value, result);
  if ((offset == 0) || ((-1) < value->s32_1a0))
  {
    return;
  }
  FUN_2d65_001ca694(value, result, word & 1);
  return;
}
