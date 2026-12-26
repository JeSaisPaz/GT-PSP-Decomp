/* GT PSP EBOOT 0x002a5bec - leaf helper */
#include "p3_alclean_04.h"
u32 p3al_p3_alclean_04_002a5bec(Arg0Object_cde8df *value, Arg1Object_ca5ef5 *object2)
{
  Frame_002a5bec frame;
  LocalView_p3_alclean_04_002a5bec_tmp *object_ptr;
  s32 state;
  u32 *aux_ptr;
  u32 offset;
  s32 status;
  u32 delta;
  s32 mode;
  u32 word;
  u8 *temp_ptr;
  temp_ptr = ((void *) value) + 0x20;
  word = value->u32_34;
  object_ptr = FUN_0042d5c4(temp_ptr, object2);
  if ((((void *) value) + 0x24) == object_ptr)
  {
    object_ptr = FUN_0042df14(temp_ptr, object2);
    if ((((void *) value) + 0x24) != object_ptr)
    {
      offset = *((u32 *) (GT_LOAD_P(u8, object2->ptr_0) + (-0xc)));
      frame.slot_4c = offset;
      delta = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc)));
      frame.slot_48 = delta;
      aux_ptr = &frame.slot_48;
      if (offset <= delta)
      {
        aux_ptr = &frame.slot_4c;
      }
      state = FUN_a961_00332170(GT_LOAD_P(u8, object2->ptr_0), GT_LOAD_P(u8, object_ptr->ptr_10), *aux_ptr);
      status = offset - delta;
      if (state != 0)
      {
        status = state;
      }
      if ((-1) < status)
      {
        object_ptr->u32_14 = word;
        return word;
      }
    }
    FUN_00384f44(frame.slot_44, object2);
    GT_STORE_P(frame.slot_44[1] , 0);
    object_ptr = FUN_0042fc44(temp_ptr, object_ptr, frame.slot_44);
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p3_alclean_04_002a5bec_tmp, frame.slot_44[0]), gen_arru8_00570fd0))
    {
      FUN_0038142c(((LocalView_p3_alclean_04_002a5bec_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_002a5bec_tmp, frame.slot_44[0]) + (-0xc))), frame.slot_50);
    }
    object_ptr->u32_14 = word;
  }
  else
  {
    word = object_ptr->u32_14;
  }
  return word;
}
