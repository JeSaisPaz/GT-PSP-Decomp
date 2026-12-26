/* GT PSP EBOOT 0x001f7990 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f7990(Arg0Object_f0ee1b *value, u32 value2)
{
  Frame_001f7990 frame;
  s32 state;
  s32 status;
  float value_f;
  float scale_f;
  FUN_001fcab0(value, value2);
  state = FUN_00164de4(value);
  scale_f = 0.0f;
  if (state == 0)
  {
    return;
  }
  state = value->s32_f8;
  value_f = 0.0f;
  if (state != 0)
  {
    do
    {
      status = FUN_001fc448(value, state);
      if (status != 0)
      {
        FUN_fe81_001677ac(state, &frame.slot_30, frame.slot_2c);
        FUN_420f_00162b20(state, &frame.slot_40, &frame.slot_3c, &frame.slot_38, &frame.slot_34);
        frame.slot_2c[0] = GenAddF((float) (frame.slot_38 + frame.slot_34), frame.slot_2c[0]);
        frame.slot_30 = GenAddF((float) (frame.slot_40 + frame.slot_3c), frame.slot_30);
        status = FUN_001630a0(state);
        if (status == 1)
        {
          label_1:
          value_f = GenAddF(value_f, frame.slot_30);

          if (scale_f < frame.slot_2c[0])
          {
            scale_f = frame.slot_2c[0];
          }
        }
        else
          if (status < 2)
        {
          if (status == 0)
          {
            label_2:
            if (value_f < frame.slot_30)
            {
              value_f = frame.slot_30;
            }

            scale_f = GenAddF(scale_f, frame.slot_2c[0]);
          }
        }
        else
        {
          if (status == 2)
            goto label_1;
          if (status == 3)
            goto label_2;
        }
        FUN_00162bf0(value_f, scale_f, state);
      }
      state = FUN_6e44_00161bcc(state);
    }
    while (state != 0);
    if ((0.0f < value_f) || (0.0f < scale_f))
    {
      FUN_c7c1_00209048(value, &frame.slot_40, &frame.slot_3c, &frame.slot_38, &frame.slot_34);
      value_f = GenAddF(value_f, (float) (frame.slot_40 + frame.slot_3c));
      scale_f = GenAddF(scale_f, (float) (frame.slot_38 + frame.slot_34));
    }
  }
  FUN_00162cf0(value_f, scale_f, value);
  return;
}
