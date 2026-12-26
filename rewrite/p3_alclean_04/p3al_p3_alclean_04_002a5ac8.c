/* GT PSP EBOOT 0x002a5ac8 - leaf helper */
#include "p3_alclean_04.h"
u32 p3al_p3_alclean_04_002a5ac8(void *value, u32 value2)
{
  Frame_002a5ac8 frame;
  LocalView_p3_alclean_04_002a5ac8_tmp *object_ptr;
  s32 state;
  u32 word;
  FUN_d690_00381eb8(frame.slot_1c, value2, frame.slot_1f);
  object_ptr = FUN_0042de0c(value + 8, frame.slot_1c);
  if ((((void *) (((LocalView_p3_alclean_04_002a5ac8_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_002a5ac8_tmp, frame.slot_1c[0]) + (-0xc))))) != gen_arru8_00570fd0) && ((state = FUN_0035c804(((LocalView_p3_alclean_04_002a5ac8_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_002a5ac8_tmp, frame.slot_1c[0]) + (-4))), 0xffffffff), state < 1)))
  {
    FUN_0038142c(((LocalView_p3_alclean_04_002a5ac8_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_002a5ac8_tmp, frame.slot_1c[0]) + (-0xc))), &frame.slot_20);
  }
  word = 0;
  if ((value + 0xc) != object_ptr)
  {
    word = object_ptr->u32_14;
  }
  return word;
}
