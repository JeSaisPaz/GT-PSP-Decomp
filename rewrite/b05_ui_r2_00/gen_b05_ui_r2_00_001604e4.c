/* GT PSP EBOOT 0x001604e4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001604e4(u8 *object, s32 value2, Arg2Object_01b368 *object3)
{
  Frame_001604e4 frame;
  s32 state;
  LocalView_b05_ui_r2_00_001604e4_ptr *object_ptr;
  if (value2 == 0)
  {
    FUN_00281b1c(frame.slot_20, gen_u8_004ef8f0 != '\0');
    if (((void *) object) != frame.slot_20)
    {
      FUN_8cdc_00257ad8(object, frame.slot_20[0]);
    }
    FUN_002579ec(frame.slot_20);
  }
  else
    if (value2 == 1)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001604e4_ptr, object3->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e30c);
    }
    state = GT_LOAD_FN(Vcall_001604e4_1, GT_LOAD_P(Vtable_001604e4_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    gen_u8_004ef8f0 = state != 0;
  }
  return;
}
