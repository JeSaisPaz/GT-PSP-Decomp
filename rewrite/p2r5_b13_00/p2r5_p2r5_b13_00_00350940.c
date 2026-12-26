/* GT PSP EBOOT 0x00350940 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00350940(u8 *value, Arg1Object_c60098 *object2)
{
  LocalView_p2r5_b13_00_00350940_ptr *object_ptr;
  LocalView_p2r5_b13_00_00350940_tmp *item_ptr;
  object_ptr = (void *) (value + 0x14);
  while (1)
  {
    item_ptr = (void *) GT_LOAD_P(Arg1Object_c60098, object_ptr->ptr_0);
    if (item_ptr == 0)
      break;
    object_ptr = ((void *) item_ptr) + 0x14;
    if (item_ptr->u32_8 <= ((u32) object2->u32_8))
    {
      object_ptr = ((void *) item_ptr) + 0x10;
    }
  }

  GT_STORE_P(object_ptr->ptr_0 , object2);
  GT_STORE_P(object2->ptr_18 , object_ptr);
  object2->u32_c = 0;
  object2->u32_10 = 0;
  object2->u32_14 = 0;
  object2->u32_0 = 0;
  return;
}
