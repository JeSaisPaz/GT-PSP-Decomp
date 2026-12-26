/* GT PSP EBOOT 0x0027a360 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_0027a360(void *value, s32 *object2, void *value3)
{
  Frame_0027a360 frame;
  LocalView_p3_alclean_04_0027a360_tmp *object_ptr;
  FUN_003304e0(gen_arru8_004fb450);
  object_ptr = FUN_003fa7d0(value + 0x20, object2);
  if (((value + 0x24) == object_ptr) || (object_ptr->s32_10 != (*object2)))
  {
    FUN_0026572c(frame.slot_30, object2);
    thunk_FUN_00257a78(frame.slot_2c, value3);
    FUN_003fabac(value + 0x20, object_ptr, frame.slot_30);
    FUN_002579ec(frame.slot_2c);
    FUN_00265d68(frame.slot_30);
  }
  FUN_c5ae_002a993c(gen_arru8_004f305c, value, object2, value3);
  FUN_0033057c(gen_arru8_004fb450);
  return;
}
