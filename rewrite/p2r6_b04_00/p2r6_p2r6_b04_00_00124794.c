/* GT PSP EBOOT 0x00124794 - leaf helper */
#include "p2r6_b04_00.h"
float p2r6_p2r6_b04_00_00124794(u32 value)
{
  Frame_00124794 frame;
  LocalView_p2r6_b04_00_00124794_tmp *aux_ptr;
  u32 result;
  float *temp_ptr;
  float value_f;
  LocalView_p2r6_b04_00_00124794_tmp *state;
  temp_ptr = &frame.slot_40;
  state = (LocalView_p2r6_b04_00_00124794_tmp *) FUN_001237bc(gt_ptr_from_u32(value));
  if (state == ((void *) ((__INTPTR_TYPE__) 3)))
  {
    frame.slot_2c = 0.0f;
    frame.slot_28 = 0.0f;
    frame.slot_24 = 0.0f;
    frame.slot_20 = 0;
    result = FUN_001237b4(value);
    FUN_00122ab8(result, &frame.slot_2c);
    FUN_00124194(&frame.slot_38, value);
    frame.slot_38 = GenSubF(frame.slot_38, frame.slot_2c);
    frame.slot_34 = GenSubF(frame.slot_34, frame.slot_28);
    frame.slot_30 = GenSubF(frame.slot_30, frame.slot_24);
    frame.slot_3c = 1.0f;
    value_f = (float) FUN_00346720(&frame.slot_38);
    frame.slot_40 = GenSubF(GenSqrtF(value_f), 2.0f);
    if (!((frame.slot_3c) < (GenSubF(GenSqrtF(value_f), 2.0f))))
    {
      temp_ptr = &frame.slot_3c;
    }
    value_f = *temp_ptr;
  }
  else
  {
    state = (LocalView_p2r6_b04_00_00124794_tmp *) FUN_d37e_001237b4(value);
    value_f = state->f32_a8;
  }
  return value_f;
}
