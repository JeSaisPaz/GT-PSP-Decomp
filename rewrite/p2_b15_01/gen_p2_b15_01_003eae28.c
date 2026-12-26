/* GT PSP EBOOT 0x003eae28 - leaf helper */
#include "p2_b15_01.h"
void gen_p2_b15_01_003eae28(Arg0Object_440e5d *object)
{
  Frame_003eae28 frame;
  u8 *cursor;
  s32 state;
  LocalView_p2_b15_01_003eae28_ptr *object_ptr;
  LocalView_p2_b15_01_003eae28_ptr2 *item_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003eae28_ptr, object->ptr_0);
  if (((void *) object_ptr) != object)
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    while (1)
    {
      item_ptr = GT_LOAD_P(LocalView_p2_b15_01_003eae28_ptr2, object_ptr->ptr_0);
      if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff), state < 1)))
      {
        FUN_0038142c(cursor + (-0xc), frame.slot_30);
      }
      thunk_FUN_2d65_00257c54(object_ptr, 0xc, 4);
      if (((void *) item_ptr) == object)
        break;
      cursor = GT_LOAD_P(void, item_ptr->voidptr_8);
      object_ptr = (void *) item_ptr;
    }

  }
  return;
}
