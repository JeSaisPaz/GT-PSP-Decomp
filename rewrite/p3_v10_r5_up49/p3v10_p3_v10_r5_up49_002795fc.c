/* GT PSP EBOOT 0x002795fc - leaf helper */
#include "p3_v10_r5_up49.h"
u32 p3v10_p3_v10_r5_up49_002795fc(Arg0Object_315c50 *value, u8 *object2, void *value3)
{
  Frame_002795fc frame;
  LocalView_p3_v10_r5_up49_002795fc_tmp *object_ptr;
  s32 state;
  FUN_003304e0(gen_arru8_004fb450);
  state = FUN_002a98bc(gen_arru8_004f305c, object2, value, value3);
  if (state == 0)
  {
    thunk_FUN_00257ab8(frame.slot_30, gen_arru8_004f2ed8);
    if (((void *) object2) != frame.slot_30)
    {
      FUN_00257ad8(object2, frame.slot_30[0]);
    }
    FUN_002579ec(frame.slot_30);
    if (value->s32_34 != 0)
    {
      object_ptr = FUN_00423d1c(((void *) value) + 0x20, value3);
      if ((((void *) object_ptr) != (((void *) value) + 0x24)) && (object2 != ((void *) (&object_ptr->u32_14))))
      {
        FUN_70d5_00257ad8(object2, object_ptr->u32_14);
      }
    }
    FUN_002a993c(gen_arru8_004f305c, value, value3, object2);
    return FUN_0033057c(gen_arru8_004fb450);
  }
  else
  {
    return FUN_0033057c(gen_arru8_004fb450);
  }
}
