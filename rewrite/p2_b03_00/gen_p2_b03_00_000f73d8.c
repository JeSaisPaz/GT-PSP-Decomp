/* GT PSP EBOOT 0x000f73d8 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f73d8(Arg0Object_d0ad12 *object, void *value2, void *value3, s32 value4)
{
  Frame_000f73d8 frame;
  u32 state;
  void *aux_ptr;
  u32 *temp_ptr;
  float value_f;
  if (value4 < 3)
  {
    frame.slot_30 = FUN_000f72d0(object, value2, value4);
    frame.slot_2c[0] = FUN_000f72d0(object, value3, value4);
    if ((frame.slot_2c[0] & frame.slot_30) != 0)
    {
      return 0;
    }
    state = frame.slot_2c[0] | frame.slot_30;
    while (state != 0)
    {
      aux_ptr = value2;
      temp_ptr = &frame.slot_30;
      if (frame.slot_30 == 0)
      {
        temp_ptr = frame.slot_2c;
        aux_ptr = value3;
      }
      state = *temp_ptr;
      if ((state & 1) == 0)
      {
        if ((state & 2) != 0)
        {
          value_f = object->f32_14;
          goto label_1;
        }
        if ((state & 4) == 0)
        {
          if ((state & 8) != 0)
          {
            value_f = object->f32_10;
            goto label_2;
          }
          if ((state & 0x10) == 0)
          {
            if ((state & 0x20) != 0)
            {
              value_f = object->f32_c;
              goto label_3;
            }
          }
          else
          {
            value_f = object->f32_0;
            label_3:
            FUN_000f7338(value_f, aux_ptr, value2, value3, 0);

          }
        }
        else
        {
          value_f = object->f32_4;
          label_2:
          FUN_000f7338(value_f, aux_ptr, value2, value3, 1);

        }
      }
      else
      {
        value_f = object->f32_8;
        label_1:
        FUN_000f7338(value_f, aux_ptr, value2, value3, 2);

      }
      state = FUN_000f72d0(object, aux_ptr, value4);
      *temp_ptr = state;
      if ((frame.slot_2c[0] & frame.slot_30) != 0)
      {
        return 0;
      }
      state = frame.slot_2c[0] | frame.slot_30;
    }

  }
  return 1;
}
