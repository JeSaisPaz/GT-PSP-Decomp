/* GT PSP EBOOT 0x00123d14 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00123d14(Arg0Object_db6b80 *value, Arg1Object_c39cbb *value2)
{
  LocalView_b04_course_03_00123d14_ptr *object_ptr;
  s32 state;
  u32 result;
  object_ptr = FUN_91c7_001233d8(value);
  state = GT_LOAD_FN(Vcall_00123d14_1, GT_LOAD_P(Vtable_00123d14_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 1);
  if (state == 0)
  {
    object_ptr = FUN_91c7_001233d8(value);
    state = GT_LOAD_FN(Vcall_00123d14_1, GT_LOAD_P(Vtable_00123d14_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0x40);
    if (state == 0)
    {
      return;
    }
    state = value->s32_1fb0;
  }
  else
  {
    state = value->s32_1fb0;
  }
  if ((-1) < state)
  {
    object_ptr = FUN_91c7_001233d8(value);
    state = GT_LOAD_FN(Vcall_00123d14_1, GT_LOAD_P(Vtable_00123d14_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0x40);
    if (state == 0)
    {
      state = value2->s32_8 + 1;
      value2->s32_8 = state;
    }
    else
    {
      state = value2->s32_8 + (-1);
      value2->s32_8 = state;
    }
    if (state < value2->s32_4)
    {
      if (state < 0)
      {
        value2->s32_8 = value2->s32_4 + (-1);
      }
    }
    else
    {
      value2->u32_8 = 0;
    }
    object_ptr = FUN_91c7_001233d8(value);
    result = GT_LOAD_FN(Vcall_00123d14_1, GT_LOAD_P(Vtable_00123d14_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0x40);
    state = FUN_00123be4(value, value2, 0, result);
    if (state == 0)
    {
      value->u8_1fcd = 0;
    }
    else
    {
      FUN_001234c8(value, value2);
      value->u8_1fcd = 0;
    }
    value->u32_1fc8 = 0;
    value->u8_1fcc = 0;
    value2->u32_c = value2->u32_8;
  }
  return;
}
