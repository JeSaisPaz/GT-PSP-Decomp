/* GT PSP EBOOT 0x00165d2c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00165d2c(u32 value, float *object2, float *object3, float *object4, float *object5)
{
  Frame_00165d2c frame;
  s32 state;
  float value_f;
  state = FUN_6e44_00161bd4(value);
  if (state == 2)
  {
    frame.slot_28 = 0.0f;
    frame.slot_24 = 0.0f;
    state = FUN_00161ce0(value);
    if (state != 0)
    {
      FUN_00165b98(state, &frame.slot_28, &frame.slot_24, 0, 0);
    }
    if (object2 != 0)
    {
      FUN_00161be8(GenSubF(*object2, frame.slot_28), value);
    }
    if (object3 != 0)
    {
      FUN_00161c14(GenSubF(*object3, frame.slot_24), value);
    }
    if (object4 != 0)
    {
      FUN_00161c40(*object4, value);
    }
    if (object5 == 0)
    {
      return;
    }
    FUN_00161c90(*object5, value);
    return;
  }
  if (state == 3)
  {
    if (object2 != 0)
    {
      FUN_00161be8(*object2, value);
    }
    if (object3 != 0)
    {
      FUN_00161c14(*object3, value);
    }
    if (object4 != 0)
    {
      FUN_00161c40(*object4, value);
    }
    if (object5 == 0)
    {
      return;
    }
    value_f = *object5;
  }
  else
  {
    if (state != 1)
    {
      return;
    }
    state = FUN_00161ce0(value);
    if (state == 0)
    {
      return;
    }
    FUN_257a_00165b98(state, &frame.slot_30, &frame.slot_2c, &frame.slot_24, &frame.slot_28);
    if (object2 != 0)
    {
      value_f = 0.0f;
      if (0.0f < frame.slot_24)
      {
        value_f = GenDivF(GenSubF(*object2, frame.slot_30), frame.slot_24);
      }
      FUN_00161be8(value_f, value);
    }
    if (object3 != 0)
    {
      value_f = 0.0f;
      if (0.0f < frame.slot_28)
      {
        value_f = GenDivF(GenSubF(*object3, frame.slot_2c), frame.slot_28);
      }
      FUN_00161c14(value_f, value);
    }
    if (object4 != 0)
    {
      value_f = 1.0f;
      if (0.0f < frame.slot_24)
      {
        value_f = GenDivF(*object4, frame.slot_24);
      }
      FUN_00161c40(value_f, value);
    }
    if (object5 == 0)
    {
      return;
    }
    value_f = 1.0f;
    if (0.0f < frame.slot_28)
    {
      value_f = GenDivF(*object5, frame.slot_28);
    }
  }
  FUN_00161c90(value_f, value);
  return;
}
