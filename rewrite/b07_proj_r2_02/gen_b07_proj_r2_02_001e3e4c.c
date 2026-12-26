/* GT PSP EBOOT 0x001e3e4c - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001e3e4c(Arg0Object_227782 *value, s32 value2)
{
  u32 result;
  u32 offset;
  u32 call_result;
  s32 state;
  u32 status;
  result = FUN_001e0ea0(value);
  offset = FUN_001e0ec8(value);
  label_1:
  status = ~offset;

  label_2:
  if (value2 < 1)
  {
    if (((s32) status) < 0)
    {
      result = FUN_001e0de0(value, result, offset);
      FUN_001e3c4c(value, result);
    }
    return (u8) (((s32) status) < 0);
  }

  offset = offset - 1;
  if ((-1) < ((s32) status))
  {
    return (u8) (0);
  }
  if ((-1) < ((s32) offset))
    goto label_3;
  offset = 0xffffffff;
  if ((value->u32_150 & 2) != 0)
    goto label_4;
  goto label_1;
  label_4:
  offset = value->s32_158 - 1;

  status = ~offset;
  if ((-1) < ((s32) offset))
  {
    label_3:
    call_result = FUN_001e0de0(value, result, offset);

    state = FUN_001e2c80(value, call_result);
    status = ~offset;
    if (state != 0)
      goto label_2;
    state = FUN_001e3520(value, call_result);
    status = ~offset;
    if (state == 0)
      goto label_2;
    value2 = value2 + (-1);
    status = FUN_001e0ec8(value);
    if (offset != status)
    {
      status = ~offset;
      goto label_2;
    }
    offset = 0xffffffff;
    goto label_1;
  }
  goto label_2;
}
