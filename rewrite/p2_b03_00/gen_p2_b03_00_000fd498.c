/* GT PSP EBOOT 0x000fd498 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000fd498(Arg0Object_dc75b8 *value, s32 value2)
{
  u32 result;
  s32 offset;
  if (value->s32_14 != 0)
  {
    value->s32_14 = value2 + value->s32_14;
  }
  if (value->s32_1c != 0)
  {
    value->s32_1c = value2 + value->s32_1c;
  }
  if (value->s32_24 != 0)
  {
    value->s32_24 = value2 + value->s32_24;
  }
  if (value->s32_c != 0)
  {
    value->s32_c = value2 + value->s32_c;
  }
  if (0 < value->s32_10)
  {
    offset = 0;
    result = value->u32_14;
    while (1)
    {
      offset = offset + 1;
      FUN_000f7578(result, value2);
      if (value->s32_10 <= offset)
        break;
      result = value->u32_14;
    }

  }
  return;
}
