/* GT PSP EBOOT 0x0027a6e0 - leaf helper */
#include "p3_alclean_04.h"
u32 p3al_p3_alclean_04_0027a6e0(void *value, s32 *object2, u32 *object3)
{
  Frame_0027a6e0 frame;
  LocalView_p3_alclean_04_0027a6e0_tmp *object_ptr;
  FUN_003304e0(gen_arru8_004fb450);
  object_ptr = FUN_003fa7d0(value + 0x20, object2);
  if (((value + 0x24) == object_ptr) || (object_ptr->s32_10 != (*object2)))
  {
    FUN_0026572c(frame.slot_30, object2);
    thunk_FUN_6c6e_00259424(frame.slot_2c, object3);
    FUN_003fabac(value + 0x20, object_ptr, frame.slot_30);
    FUN_002579ec(frame.slot_2c);
    FUN_00265d68(frame.slot_30);
  }
  else
    if (object3 != (((void *) object_ptr) + 0x14))
  {
    FUN_00257ad8(((void *) object_ptr) + 0x14, *object3);
  }
  FUN_02f4_002a993c(gen_arru8_004f305c, value, object2, object3);
  return FUN_0033057c(gen_arru8_004fb450);
}
