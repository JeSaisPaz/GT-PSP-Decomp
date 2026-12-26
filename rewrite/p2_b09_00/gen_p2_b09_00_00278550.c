/* GT PSP EBOOT 0x00278550 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_00278550(u32 value, Arg1Object_ca9f37 *object2, u32 value3)
{
  Frame_00278550 frame;
  (void) value;
  if (object2->s32_0 != 0)
  {
    FUN_00272aa0(frame.slot_20);
    object2 = GT_LOAD_P(void, object2->voidptr_0);
    if (object2 == 0)
    {
      FUN_00257b7c(gen_str_004ad358);
    }
    GT_LOAD_FN(Vcall_00278550_1, GT_LOAD_P(Vtable_00278550_object2, object2->ptr_0)->ptr_20)(object2, frame.slot_20, value3);
    FUN_002579ec(frame.slot_20);
  }
  return;
}
