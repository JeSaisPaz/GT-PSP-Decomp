/* GT PSP EBOOT 0x0020f69c - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020f69c(Arg0Object_a1687e *value, s32 value2)
{
  u32 word;
  word = 1;
  FUN_00330888(((void *) value) + 0x10);
  if (value2 == 2)
  {
    if (value->u8_40 == '\0')
    {
      if (value->u8_41 == '\0')
      {
        value->u32_c = 2;
      }
      else
      {
        word = 0;
      }
    }
    else
    {
      word = 0;
    }
  }
  else
  {
    value->s32_c = value2;
  }
  FUN_00330b24(((void *) value) + 0x10);
  return word;
}
