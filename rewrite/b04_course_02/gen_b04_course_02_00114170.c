/* GT PSP EBOOT 0x00114170 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00114170(u32 value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  s32 state;
  u32 word;
  u32 result;
  u32 call_result;
  state = FUN_4fae_00113888(gt_ptr_from_u32(value));
  if (state == 0)
  {
    state = FUN_4fae_00113890(gt_ptr_from_u32(value));
    if (state != 0)
    {
      result = 0xc;
      call_result = 0xffffffff;
      goto label_1;
    }
    state = FUN_4fae_00113898(gt_ptr_from_u32(value));
    if (state != 0)
    {
      if (value3 != '\0')
      {
        return;
      }
      goto label_2;
    }
    if (value2 < 0xd)
    {
      word = 1 << (value2 & 0x1f);
      if ((word & 0x25a) != 0)
      {
        result = 5;
        call_result = 0xffffffff;
        goto label_1;
      }
      if ((word & 0x1924) == 0)
        goto label_3;
    }
    else
    {
      label_3:
      if (value3 == '\0')
        goto label_4;

    }
    result = 0;
    call_result = 0xffffffff;
  }
  else
  {
    if (value2 < 0xf)
    {
      word = 1 << (value2 & 0x1f);
      if ((word & 0x6485) != 0)
      {
        label_4:
        result = 0xb;

        call_result = 0;
        goto label_1;
      }
      if ((word & 0xb72) != 0)
      {
        result = 0xb;
        call_result = 1;
        goto label_1;
      }
    }
    label_2:
    result = 3;

    call_result = 0xffffffff;
  }
  label_1:
  FUN_00113ecc(value, result, call_result);

  return;
}
