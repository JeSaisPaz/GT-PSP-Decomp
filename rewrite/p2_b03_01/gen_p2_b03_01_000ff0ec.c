/* GT PSP EBOOT 0x000ff0ec - leaf helper */
#include "p2_b03_01.h"
u32 gen_p2_b03_01_000ff0ec(Arg0Object_a3ca00 *value, u32 value2, Arg3Object_c76783 *object3, Arg3Object_c76783 *object4)
{
  Frame_000ff0ec frame;
  s32 state;
  if (value->s32_8c != 0)
  {
    if (value->s32_90 != 0)
    {
      state = FUN_000f78f8(((void *) value) + 0x20, &frame.slot_50, frame.slot_44, object3, object4);
      if (state == 0)
      {
        return state;
      }
      return FUN_9866_000fddb8(value, value2, ((void *) value) + 0x20, &frame.slot_50, frame.slot_44, 0, value->s32_94 + (-1), 0);
    }
  }
  frame.slot_50 = GenSubF(object4->f32_0, object3->f32_0);
  frame.slot_4c = GenSubF(object4->f32_4, object3->f32_4);
  frame.slot_48 = GenSubF(object4->f32_8, object3->f32_8);
  FUN_c4f7_00375bac(frame.slot_38, object3, 0xc);
  FUN_c4f7_00375bac(frame.slot_2c, &frame.slot_50, 0xc);
  return FUN_00104a14(value2, value, frame.slot_38);
}
