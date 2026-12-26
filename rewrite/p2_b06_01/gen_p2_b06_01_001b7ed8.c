/* GT PSP EBOOT 0x001b7ed8 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b7ed8(u32 value, u8 *object2, Arg2Object_0542ef *object3)
{
  Frame_001b7ed8 frame;
  if (object3->s32_0 == 0)
  {
    FUN_6c6e_00272aa0(&frame.slot_20, &frame.slot_1c);
    if (((void *) object2) != (&frame.slot_20))
    {
      FUN_00257ad8(object2, frame.slot_20);
    }
    return FUN_002579ec(&frame.slot_20);
  }
  else
  {
    frame.slot_1c = value;
    thunk_FUN_1eba_00272aac(frame.slot_18, &frame.slot_1c);
    object3 = GT_LOAD_P(void, object3->voidptr_0);
    if (object3 == 0)
    {
      FUN_00257b7c(gen_str_004a1ca0);
    }
    GT_LOAD_FN(Vcall_001b7ed8_1, GT_LOAD_P(Vtable_001b7ed8_object3, object3->ptr_0)->ptr_1c)(object3, object2, frame.slot_18);
    return FUN_002579ec(frame.slot_18);
  }
}
