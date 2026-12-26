/* GT PSP EBOOT 0x0016029c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_0016029c(u8 *object, s32 value2, Arg2Object_9375a8 *object3)
{
  Frame_0016029c frame;
  LocalView_b05_ui_r2_00_0016029c_ptr *object_ptr;
  if (value2 == 0)
  {
    FUN_00281b1c(frame.slot_20, gen_data_004ef8f4);
    if (((void *) object) != frame.slot_20)
    {
      FUN_8cdc_00257ad8(object, frame.slot_20[0]);
    }
    FUN_002579ec(frame.slot_20);
  }
  else
    if (value2 == 1)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_0016029c_ptr, object3->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e30c);
    }
    gen_data_004ef8f4 = GT_LOAD_FN(Vcall_0016029c_1, GT_LOAD_P(Vtable_0016029c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  }
  return;
}
