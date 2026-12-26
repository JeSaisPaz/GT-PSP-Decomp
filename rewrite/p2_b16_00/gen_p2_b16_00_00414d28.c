/* GT PSP EBOOT 0x00414d28 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_00414d28(Arg0Object_c8b294 *object)
{
  Frame_00414d28 frame;
  void *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2_b16_00_00414d28_ptr2 *object_ptr;
  LocalView_p2_b16_00_00414d28_ptr3 *item_ptr;
  s32 state;
  object_ptr = GT_LOAD_P(LocalView_p2_b16_00_00414d28_ptr2, object->ptr_0);
  if (((void *) object_ptr) != object)
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
    while (1)
    {
      item_ptr = GT_LOAD_P(LocalView_p2_b16_00_00414d28_ptr3, object_ptr->ptr_0);
      if (aux_ptr != 0)
      {
        FUN_4202_00257930(aux_ptr);
      }
      temp_ptr = (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_8)) + (-0xc));
      if ((temp_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_8)) + (-4)), 0xffffffff), state < 1)))
      {
        FUN_0038142c(temp_ptr, frame.slot_30);
      }
      thunk_FUN_2d65_00257c54(object_ptr, 0x10, 4);
      if (((void *) object) == item_ptr)
        break;
      aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_c);
      object_ptr = (void *) item_ptr;
    }

  }
  return;
}
