/* GT PSP EBOOT 0x001628d8 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001628d8(Arg0Object_6deacf *value, s32 value2, s32 value3, s32 value4, s32 value5)
{
  s16 state;
  LocalView_b05_ui_r2_00_001628d8_tmp *object_ptr;
  s32 status;
  status = FUN_00162174(value);
  if (value2 < 0)
  {
    value2 = 0;
  }
  if (status != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001628d8_tmp, value->ptr_80);
    if (value5 < 0)
    {
      value5 = 0;
    }
    if (value3 < 0)
    {
      value3 = 0;
    }
    if (value4 < 0)
    {
      value4 = 0;
    }
    if (value2 != object_ptr->s16_28)
    {
      object_ptr->s16_28 = (s16) value2;
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001628d8_tmp, value->ptr_80);
      value->u32_e4 = value->u32_e4 | 4;
    }
    if (value3 == object_ptr->s16_2a)
    {
      state = object_ptr->s16_2c;
    }
    else
    {
      object_ptr->s16_2a = (s16) value3;
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001628d8_tmp, value->ptr_80);
      value->u32_e4 = value->u32_e4 | 4;
      state = object_ptr->s16_2c;
    }
    if (value4 == state)
    {
      state = object_ptr->s16_2e;
    }
    else
    {
      object_ptr->s16_2c = (s16) value4;
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001628d8_tmp, value->ptr_80);
      value->u32_e4 = value->u32_e4 | 4;
      state = object_ptr->s16_2e;
    }
    if (value5 != state)
    {
      object_ptr->s16_2e = (s16) value5;
      value->u32_e4 = value->u32_e4 | 4;
    }
  }
  return;
}
