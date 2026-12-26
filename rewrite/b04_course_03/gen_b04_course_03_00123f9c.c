/* GT PSP EBOOT 0x00123f9c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00123f9c(Arg0Object_17cbc5 *value, s32 value2)
{
  u8 word;
  u8 data_word;
  LocalView_b04_course_03_00123f9c_ptr *object_ptr;
  s32 offset;
  s32 state;
  s32 status;
  word = 0;
  object_ptr = FUN_91c7_001233d8(value);
  offset = GT_LOAD_FN(Vcall_00123f9c_1, GT_LOAD_P(Vtable_00123f9c_ptr, object_ptr->ptr_0)->ptr_2c)(object_ptr, 2);
  status = 0;
  if (offset != 0)
  {
    while (offset = status, status = FUN_000d5f80(value2), offset < status)
    {
      state = FUN_000d90e4(gt_ptr_from_u32(value2), offset);
      status = offset + 1;
      if ((state != 0) && ((offset = FUN_000ddb90(value2, offset), offset != 0)))
      {
        word = 1;
      }
    }

    status = FUN_000d2358(value2 + 4);
    if ((status == 7) && ((status = FUN_73c9_001233b4(value), status != 0)))
    {
      data_word = value->u8_1fce;
    }
    else
    {
      if (!word)
        goto label_1;
      data_word = value->u8_1fce;
    }
    value->u8_1fce = data_word ^ 1;
  }
  label_1:
  object_ptr = FUN_91c7_001233d8(value);

  status = GT_LOAD_FN(Vcall_00123f9c_1, GT_LOAD_P(Vtable_00123f9c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0x80);
  if ((status != 0) && ((status = value->s32_1fc0 + 1, value->s32_1fc0 = status, 2 < status)))
  {
    value->u32_1fc0 = 0;
  }
  return;
}
