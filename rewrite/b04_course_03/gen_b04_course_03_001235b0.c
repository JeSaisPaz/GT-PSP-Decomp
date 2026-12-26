/* GT PSP EBOOT 0x001235b0 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_001235b0(Arg0Object_0db467 *value, u32 value2)
{
  u32 result;
  s32 offset;
  LocalView_b04_course_03_001235b0_ptr *object_ptr;
  s32 delta;
  s32 distance;
  distance = 0;
  result = FUN_001235a8(value);
  offset = FUN_000d61c8(value2, result);
  result = FUN_001233d8(value);
  FUN_00121c7c(result, 0x20);
  result = FUN_001233d8(value);
  FUN_00121bcc(result, 4);
  object_ptr = FUN_91c7_001233d8(value);
  delta = GT_LOAD_FN(Vcall_001235b0_1, GT_LOAD_P(Vtable_001235b0_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 1);
  if (delta != 0)
  {
    distance = -1;
  }
  object_ptr = FUN_91c7_001233d8(value);
  delta = GT_LOAD_FN(Vcall_001235b0_1, GT_LOAD_P(Vtable_001235b0_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 2);
  if (delta != 0)
  {
    distance = 1;
  }
  offset = distance + offset;
  if (offset < 0)
  {
    offset = FUN_000d6168(value2);
    offset = offset + (-1);
  }
  delta = FUN_000d6168(value2);
  if ((delta + (-1)) < offset)
  {
    offset = 0;
  }
  result = FUN_001235a8(value);
  delta = FUN_000d61c8(value2, result);
  if (offset == delta)
  {
    result = 0;
  }
  else
  {
    while (1)
    {
      result = FUN_000d6170(value2, offset);
      delta = FUN_000ddadc(gt_ptr_from_u32(value2), result);
      if (delta == 0)
        break;
      offset = offset + distance;
      if (offset < 0)
      {
        offset = FUN_000d6168(value2);
        offset = offset + (-1);
      }
      delta = FUN_000d6168(value2);
      if ((delta + (-1)) < offset)
      {
        offset = 0;
      }
    }

    result = FUN_001235a8(value);
    delta = FUN_000d61c8(value2, result);
    if (delta == offset)
    {
      result = 0;
    }
    else
    {
      result = FUN_000d6170(value2, offset);
      FUN_8cdc_00123440(value, result);
      result = 1;
      value->u8_1fc5 = 1;
    }
  }
  return result;
}
