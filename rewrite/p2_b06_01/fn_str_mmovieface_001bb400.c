/* GT PSP EBOOT 0x001bb400 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bb400(u32 value, u32 value2, s32 value3, Arg3Object_37a872 *object4)
{
  Frame_001bb400 frame;
  s32 state;
  LocalView_p2_b06_01_001bb400_ptr *object_ptr;
  (void) value;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb400_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
    }
    state = GT_LOAD_FN(Vcall_001bb400_1, GT_LOAD_P(Vtable_001bb400_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_001bae4c(frame.slot_20, value2);
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    FUN_001bb39c(frame.slot_20[0], state != 0);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
