/* GT PSP EBOOT 0x00123278 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00123278(Arg0Object_b84672 *value)
{
  LocalView_b04_course_03_00123278_ptr *object_ptr;
  LocalView_b04_course_03_00123278_tmp *item_ptr;
  s32 offset;
  offset = 0;
  object_ptr = GT_LOAD_P(void, value->voidptr_1f70);
  item_ptr = (void *) value;
  while (1)
  {
    offset = offset + 1;
    GT_LOAD_FN(Vcall_00123278_1, GT_LOAD_P(Vtable_00123278_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr);
    if (offset == 0xd)
      break;
    object_ptr = GT_LOAD_P(LocalView_b04_course_03_00123278_ptr, item_ptr->ptr_1f74);
    item_ptr = ((void *) item_ptr) + 4;
  }

  value->u32_1fb0 = 0xffffffff;
  value->u32_1fa4 = value->u32_1f70;
  return;
}
