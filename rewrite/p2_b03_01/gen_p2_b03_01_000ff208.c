/* GT PSP EBOOT 0x000ff208 - leaf helper */
#include "p2_b03_01.h"
u32 gen_p2_b03_01_000ff208(Arg0Object_a3ca00 *value, u32 value2, void *value3, void *value4)
{
  Frame_000ff208 frame;
  s32 state;
  if (value->s32_8c != 0)
  {
    if (value->s32_90 != 0)
    {
      state = FUN_000f7728(((void *) value) + 0x20, frame.slot_50, frame.slot_44, value3, value4);
      if (state == 0)
      {
        return state;
      }
      return FUN_000fddb8(value, value2, ((void *) value) + 0x20, frame.slot_50, frame.slot_44, 0, value->s32_94 + (-1), 0);
    }
  }
  FUN_33d3_00375bac(frame.slot_38, value3, 0xc);
  FUN_33d3_00375bac(frame.slot_2c, value4, 0xc);
  return FUN_00104a14(value2, value, frame.slot_38);
}
