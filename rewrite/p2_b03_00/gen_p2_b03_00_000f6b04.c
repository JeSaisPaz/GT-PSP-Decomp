/* GT PSP EBOOT 0x000f6b04 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6b04(Arg0Object_2111a3 *value, Arg1Object_7db514 *value2, void *object3, void *object4)
{
  Frame_000f6b04 frame;
  s32 state;
  u32 word;
  frame.slot_20 = 0;
  frame.slot_1c = -1;
  state = FUN_000f6bd8(GT_LOAD_P(void, value->voidptr_4), frame.slot_50, object3, object4);
  word = 0xffffffff;
  if (state != 0)
  {
    FUN_003b7e68(value2, frame.slot_34);
    value2->f32_14 = GenBitsF32((u32) 0x3f000000);
    if (frame.slot_1c < 0)
    {
      frame.slot_20 = 0xffffffff;
    }
    value2->u32_18 = 0;
    value2->f32_10 = GenBitsF32((u32) 0x3f000000);
    word = frame.slot_20;
  }
  return word;
}
