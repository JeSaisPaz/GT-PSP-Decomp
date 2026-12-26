/* GT PSP EBOOT 0x002bb770 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_002bb770(Arg0Object_d0cec9 *value, void *value2, void *value3)
{
  LocalView_p3_alclean_04_002bb770_tmp *object_ptr;
  void *cursor;
  if (value2 == 0)
  {
    cursor = GT_LOAD_P(void, value->voidptr_4);
    GT_STORE_P(value->ptr_4 , value3);
  }
  else
  {
    object_ptr = (value->s32_c * 8) + value2;
    cursor = GT_LOAD_P(void, object_ptr->voidptr_1c);
    GT_STORE_P(object_ptr->ptr_1c , value3);
  }
  GT_STORE_P(*((GT_PTR32(void) *) (((value->s32_c * 8) + value3) + 0x18)), value2);
  if (cursor == 0)
  {
    GT_STORE_P(value->ptr_8 , value3);
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) (((value->s32_c * 8) + cursor) + 0x18)), value3);
  }
  GT_STORE_P(*((GT_PTR32(void) *) (((value->s32_c * 8) + value3) + 0x1c)), cursor);
  return;
}
