/* GT PSP EBOOT 0x00279d6c - leaf helper */
#include "p2_b09_00.h"
u32 gen_p2_b09_00_00279d6c(u32 value, u8 *object2, Arg2Object_ac5916 *object3)
{
  Frame_00279d6c frame;
  (void) value;
  if (object3->s32_0 == 0)
  {
    FUN_00272aa0(&frame.slot_20);
    if (((void *) object2) != (&frame.slot_20))
    {
      FUN_00257ad8(object2, frame.slot_20);
    }
    return FUN_002579ec(&frame.slot_20);
  }
  else
  {
    FUN_00272aa0(frame.slot_1c);
    object3 = GT_LOAD_P(void, object3->voidptr_0);
    if (object3 == 0)
    {
      FUN_00257b7c(gen_str_004ad358);
    }
    GT_LOAD_FN(Vcall_00279d6c_1, GT_LOAD_P(Vtable_00279d6c_object3, object3->ptr_0)->ptr_1c)(object3, object2, frame.slot_1c);
    return FUN_002579ec(frame.slot_1c);
  }
}
