/* GT PSP EBOOT 0x000f6d1c - leaf helper */
#include "p2_b03_00.h"
Arg0Object_5f8e73 *gen_p2_b03_00_000f6d1c(Arg0Object_5f8e73 *object, Arg1Object_31e67e *object2, void *object3)
{
  Frame_000f6d1c frame;
  if (object2->s32_4 == 0)
  {
    if (object2->s32_0 != 0)
    {
      FUN_000ff2fc(&frame.slot_20, object2->s32_0, object3);
      object->u32_4 = frame.slot_1c;
      object->u32_0 = frame.slot_20;
      object->u32_8 = frame.slot_18;
    }
  }
  else
  {
    FUN_000fcd94(&frame.slot_30, object2->s32_4, object3);
    object->u32_4 = frame.slot_2c;
    object->u32_0 = frame.slot_30;
    object->u32_8 = frame.slot_28;
  }
  return object;
}
