/* GT PSP EBOOT 0x00350e98 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00350e98(Arg0Object_bc2d8a *object, void *value2)
{
  LocalView_p2r5_b13_00_00350e98_ptr *object_ptr;
  LocalView_p2r5_b13_00_00350e98_tmp *item_ptr;
  if (value2 != 0)
  {
    item_ptr = 0;
    object_ptr = (void *) (&object->u32_10);
    do
    {
      item_ptr = ((void *) item_ptr) + 1;
      object_ptr->u32_18 = 0;
      object_ptr->u32_14 = 0;
      object_ptr->u32_10 = 0;
      object_ptr->u32_c = 0;
      object_ptr->u32_20 = 0;
      object_ptr->u32_1c = 0;
      object_ptr->u32_24 = 0;
      object_ptr = (void *) (&object_ptr->u32_1c);
    }
    while (value2 != item_ptr);
  }
  object->u32_18 = 0;
  object->u32_8 = 0;
  object->u32_10 = 0;
  item_ptr = FUN_00350810(object);
  GT_STORE_P(object->ptr_14 , item_ptr);
  GT_STORE_P(item_ptr->ptr_18 , (void *) (&object->ptr_14));
  GT_LOAD_P(LocalView_p2r5_b13_00_00350e98_tmp, object->ptr_14)->u32_4 = object->u32_0;
  GT_LOAD_P(LocalView_p2r5_b13_00_00350e98_tmp, object->ptr_14)->u32_8 = object->u32_4;
  return;
}
