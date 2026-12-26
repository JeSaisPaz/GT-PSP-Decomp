/* GT PSP EBOOT 0x00211ba8 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00211ba8(u32 value, Arg1Object_0e185a *object2, Arg1Object_0e185a *object3)
{
  Frame_00211ba8 frame;
  s32 state;
  s32 status;
  u32 mode;
  (void) value;
  state = FUN_00161ce0(object2->u32_0);
  status = FUN_00161ce0(object3->u32_0);
  if (state == status)
  {
    if (((s32) object2->u32_28) < ((s32) object3->u32_28))
    {
      return 1;
    }
    if (((s32) object3->u32_28) < ((s32) object2->u32_28))
    {
      return 0;
    }
    mode = object2->u32_0;
  }
  else
  {
    FUN_00165b98(state, &frame.slot_30, &frame.slot_2c, 0, 0);
    FUN_00165b98(status, &frame.slot_28, &frame.slot_24, 0, 0);
    if (frame.slot_2c < frame.slot_24)
    {
      return 1;
    }
    if (frame.slot_24 < frame.slot_2c)
    {
      return 0;
    }
    if (frame.slot_30 < frame.slot_28)
    {
      return 1;
    }
    if (frame.slot_28 < frame.slot_30)
    {
      return 0;
    }
    FUN_5eb6_00165b98(object2->u32_0, &frame.slot_30, &frame.slot_2c, 0, 0);
    FUN_5eb6_00165b98(object3->u32_0, &frame.slot_28, &frame.slot_24, 0, 0);
    if (frame.slot_2c < frame.slot_24)
    {
      return 1;
    }
    if (frame.slot_24 < frame.slot_2c)
    {
      return 0;
    }
    if (frame.slot_30 < frame.slot_28)
    {
      return 1;
    }
    if (frame.slot_28 < frame.slot_30)
    {
      return 0;
    }
    mode = object2->u32_0;
  }
  if (mode < object3->u32_0)
  {
    return 1;
  }
  return 0;
}
