/* GT PSP EBOOT 0x0041b510 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_0041b510(Arg0Object_aaa8cf *object)
{
  u32 *aux_ptr;
  LocalView_p2_b16_00_0041b510_ptr3 *object_ptr;
  LocalView_p2_b16_00_0041b510_ptr3 *item_ptr;
  item_ptr = GT_LOAD_P(LocalView_p2_b16_00_0041b510_ptr3, object->ptr_0);
  if (((void *) item_ptr) != object)
  {
    aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
    while (1)
    {
      object_ptr = (void *) aux_ptr;
      FUN_002579ec(((void *) item_ptr) + 8);
      thunk_FUN_2d65_00257c54(item_ptr, 0xc, 4);
      if (((void *) object) == object_ptr)
        break;
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
      item_ptr = object_ptr;
    }

  }
  return;
}
