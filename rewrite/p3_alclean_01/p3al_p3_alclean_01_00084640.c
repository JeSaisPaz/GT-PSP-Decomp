/* GT PSP EBOOT 0x00084640 - leaf helper */
#include "p3_alclean_01.h"
Arg0Object_f77afa *p3al_p3_alclean_01_00084640(Arg0Object_f77afa *object, Arg1Object_07eb58 *value2, s32 value3)
{
  LocalView_p3_alclean_01_00084640_tmp *object_ptr;
  Arg0Object_f77afa *item_ptr;
  item_ptr = (Arg0Object_f77afa *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value2) + (value2->s32_48 * 0xc))) + 0x1c)))) + (value3 * 8));
  object->u32_0 = item_ptr->u32_0;
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00084640_tmp, item_ptr->ptr_4);
  GT_STORE_P(object->ptr_4 , object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  return object;
}
