/* GT PSP EBOOT 0x0011bde8 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011bde8(Arg0Object_a31912 *object)
{
  LocalView_b04_course_02_0011bde8_ptr *object_ptr;
  LocalView_b04_course_02_0011bde8_ptr2 *item_ptr;
  s32 offset;
  offset = 0;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1dc8);
  item_ptr = (void *) object;
  do
  {
    object_ptr = GT_LOAD_P(void, item_ptr->voidptr_250);
    offset = offset + 1;
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0011bde8_1, GT_LOAD_P(Vtable_0011bde8_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
      item_ptr->u32_250 = 0;
    }
    item_ptr = ((void *) item_ptr) + 4;
  }
  while (offset != 0xd);
  FUN_00121ff8(object);
  return;
}
