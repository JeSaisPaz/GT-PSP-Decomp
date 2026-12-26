/* GT PSP EBOOT 0x0008312c - leaf helper */
#include "p3_alclean_01.h"
Arg0Object_0a795e *p3al_p3_alclean_01_0008312c(Arg0Object_0a795e *object, Arg1Object_04994d *value2, s32 value3)
{
  LocalView_p3_alclean_01_0008312c_tmp *object_ptr;
  Arg0Object_0a795e *item_ptr;
  item_ptr = (Arg0Object_0a795e *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value2) + (value2->s32_54 * 0xc))) + 0x28)))) + (value3 * 8));
  object->u32_0 = item_ptr->u32_0;
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_01_0008312c_tmp, item_ptr->ptr_4);
  GT_STORE_P(object->ptr_4 , object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  return object;
}
