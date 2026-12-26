/* GT PSP EBOOT 0x00123440 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00123440(Arg0Object_0b3662 *value, s32 value2)
{
  LocalView_b04_course_03_00123440_ptr *object_ptr;
  LocalView_b04_course_03_00123440_tmp *item_ptr;
  s32 offset;
  if (value->s32_1fb0 != value2)
  {
    value->u8_1fc5 = 1;
    offset = 0;
    object_ptr = GT_LOAD_P(LocalView_b04_course_03_00123440_ptr, value->ptr_1f70);
    item_ptr = (void *) value;
    while (1)
    {
      offset = offset + 1;
      GT_LOAD_FN(Vcall_00123440_1, GT_LOAD_P(Vtable_00123440_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr);
      if (offset == 0xd)
        break;
      object_ptr = GT_LOAD_P(LocalView_b04_course_03_00123440_ptr, item_ptr->ptr_1f74);
      item_ptr = ((void *) item_ptr) + 4;
    }

  }
  value->s32_1fb0 = value2;
  value->s32_20c8 = value2;
  return;
}
