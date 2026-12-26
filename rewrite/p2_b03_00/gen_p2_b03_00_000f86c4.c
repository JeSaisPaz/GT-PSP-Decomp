/* GT PSP EBOOT 0x000f86c4 - leaf helper */
#include "p2_b03_00.h"
Arg0Object_fa8496 *gen_p2_b03_00_000f86c4(Arg0Object_fa8496 *object, Arg1Object_3fed8a *value2)
{
  LocalView_p2_b03_00_000f86c4_tmp *object_ptr;
  Arg0Object_fa8496 *item_ptr;
  item_ptr = GT_LOAD_P(Arg0Object_fa8496, value2->ptr_2c);
  object->u32_0 = item_ptr->u32_0;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f86c4_tmp, item_ptr->ptr_4);
  GT_STORE_P(object->ptr_4 , object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  return object;
}
