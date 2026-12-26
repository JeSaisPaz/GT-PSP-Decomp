/* GT PSP EBOOT 0x0027e07c - leaf helper */
#include "p3_alclean_04.h"
Arg0Object_5c69d6 *p3al_p3_alclean_04_0027e07c(Arg0Object_5c69d6 *object, void *value2, void *value3)
{
  Frame_0027e07c frame;
  LocalView_p3_alclean_04_0027e07c_tmp *object_ptr;
  void *aux_ptr;
  thunk_FUN_d970_00257ab8(object, gen_arrs32_004f2ed8);
  FUN_6d07_0027d8a0(frame.slot_2c, value2, value3);
  if (frame.slot_2c[0] != 0)
  {
    object_ptr = FUN_67ec_00425370(value2 + 0x14, frame.slot_2c);
    if ((value2 + 0x18) != object_ptr)
    {
      FUN_00294c1c(&frame.slot_30, 2);
      if (((void *) object) != (&frame.slot_30))
      {
        FUN_70d5_00257ad8(object, frame.slot_30);
      }
      FUN_4202_002579ec(&frame.slot_30);
      aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_04_NestedView_0027e07c_1, object->ptr_0)->voidptr_14);
      if (aux_ptr != (&object_ptr->u32_10))
      {
        FUN_56a5_00257ad8(aux_ptr, object_ptr->u32_10);
        aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_04_NestedView_0027e07c_1, object->ptr_0)->voidptr_14);
      }
      if (((void *) (((u8 *) aux_ptr) + 4)) != (&object_ptr->u32_14))
      {
        FUN_56a5_00257ad8((void *) (((u8 *) aux_ptr) + 4), object_ptr->u32_14);
      }
    }
  }
  FUN_4202_002579ec(frame.slot_2c);
  return object;
}
