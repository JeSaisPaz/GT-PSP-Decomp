/* GT PSP EBOOT 0x001e3c4c - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001e3c4c(Arg0Object_63a7eb *value, s32 value2)
{
  s32 offset;
  FUN_003304e0(gen_arru8_004f175c);
  if (((-1) < value->s32_19c) && (value->s32_1a4 < 0))
  {
    FUN_2d65_001e2d0c(value, value->s32_19c, 0);
  }
  value->s32_19c = value2;
  if (value2 < 0)
  {
    offset = FUN_192f_001e2b00(value);
    if (offset < 1)
    {
      offset = value->s32_19c;
      goto label_1;
    }
    value->u32_19c = 0;
  }
  else
  {
    offset = FUN_192f_001e2b00(value);
    if (value2 < offset)
    {
      offset = value->s32_19c;
      goto label_1;
    }
    value->s32_19c = offset + (-1);
  }
  offset = value->s32_19c;
  label_1:
  value->u32_1d8 = 1;

  if (((-1) < offset) && (value->s32_1a4 < 0))
  {
    FUN_6639_001e2d0c(value, offset, value->u32_150 & 1);
  }
  return FUN_0033057c(gen_arru8_004f175c);
}
