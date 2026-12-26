/* GT PSP EBOOT 0x001b6b88 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b6b88(u32 value, Arg1Object_ef9e37 *object2, u32 value3)
{
  Frame_001b6b88 frame;
  if (object2->s32_0 != 0)
  {
    frame.slot_20 = value;
    thunk_FUN_6c6e_00272aac(frame.slot_1c, &frame.slot_20);
    object2 = GT_LOAD_P(void, object2->voidptr_0);
    if (object2 == 0)
    {
      FUN_00257b7c(gen_str_004a1ca0);
    }
    GT_LOAD_FN(Vcall_001b6b88_1, GT_LOAD_P(Vtable_001b6b88_object2, object2->ptr_0)->ptr_20)(object2, frame.slot_1c, value3);
    FUN_002579ec(frame.slot_1c);
  }
  return;
}
