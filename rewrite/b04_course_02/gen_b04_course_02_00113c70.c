/* GT PSP EBOOT 0x00113c70 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00113c70(Arg0Object_79ceea *value)
{
  s8 state;
  s32 offset;
  LocalView_b04_course_02_00113c70_tmp2 *object_ptr;
  offset = FUN_001237bc(GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c));
  if (offset == 3)
  {
    offset = (u32) FUN_00123bc8(GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c), 0x1a);
    object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c);
    if (offset == 0)
    {
      label_1:
      offset = object_ptr->s32_1fc8;

    }
    else
    {
      offset = object_ptr->s32_1fc8;
      if (object_ptr->s8_1fcd == '\0')
      {
        object_ptr->s32_1fc8 = offset + 1;
        object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c);
        goto label_1;
      }
    }
    if (offset < 0x709)
    {
      state = object_ptr->s8_1fcc;
      goto label_2;
    }
    object_ptr->u8_1fcd = 1;
    GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c)->u32_1fc8 = 0;
    object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c);
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c);
  }
  state = object_ptr->s8_1fcc;
  label_2:
  if (state == '\x01')
  {
    offset = object_ptr->s32_1fc8;
    if (object_ptr->s8_1fcd == '\0')
    {
      object_ptr->s32_1fc8 = offset + 1;
      object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c);
      offset = object_ptr->s32_1fc8;
    }
    if (0x708 < offset)
    {
      object_ptr->u8_1fcd = 1;
      GT_LOAD_P(LocalView_b04_course_02_00113c70_tmp2, value->ptr_c)->u32_1fc8 = 0;
    }
  }

  return;
}
