/* GT PSP EBOOT 0x001e0f44 - leaf helper */
#include "b07_proj_r2_02.h"
s32 gen_b07_proj_r2_02_001e0f44(Arg0Object_2f1d8c *value, u32 value2, Arg2Object_40e6c5 *value3)
{
  s32 state;
  u32 result;
  s32 word;
  s32 offset;
  (void) value2;
  state = fn_str_onkeyrelease_0016afac(value, value2, value3);
  if (state != 0)
  {
    return state;
  }
  offset = value3->s32_28;
  if (offset == 0xfee6)
  {
    label_1:
    result = FUN_001e0ea0(value);

    value->u32_1ac = result;
    word = 1;
  }
  else
  {
    if (0xfee6 < offset)
    {
      if ((offset != 0xff51) && (offset != 0xff96))
        goto label_2;
      goto label_1;
    }
    if (offset == 0xfee4)
      goto label_1;
    label_2:
    if (offset == 0xfee7)
      goto label_1;

    if (offset < 0xfee8)
    {
      word = 0;
      if (offset == 0xfee5)
        goto label_1;
    }
    else
      if ((offset == 0xff53) || ((word = 0, offset == 0xff98)))
      goto label_1;
  }
  if (offset != 0xff52)
  {
    if (offset < 0xff53)
    {
      if ((offset - 0xfee4U) < 2)
        goto label_3;
    }
    else
      if (offset == 0xff97)
      goto label_3;
    if (offset != 0xff54)
    {
      if (offset < 0xff55)
      {
        if (1 < (offset - 0xfee6U))
        {
          return word;
        }
      }
      else
        if (offset != 0xff99)
      {
        return word;
      }
    }
  }
  label_3:
  result = FUN_001e0ec8(value);

  value->u32_1b0 = result;
  return 1;
}
