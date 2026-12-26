/* GT PSP EBOOT 0x001b1e70 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b1e70(Arg0Object_44be1a *value, s32 value2)
{
  Frame_001b1e70 frame;
  s32 state;
  u32 result;
  void *aux_ptr;
  u32 call_result;
  if ((value->s32_124 == 0) || (value->u8_158 == '\0'))
  {
    result = FUN_0031c68c(&value->u32_138, value2);
  }
  else
  {
    aux_ptr = &value->u32_138;
    call_result = value->u32_138;
    state = FUN_77e4_0031c68c(aux_ptr, value2);
    result = 0;
    if (state != 0)
    {
      if (value2 < 1)
      {
        state = FUN_001b1b3c(value, value->u32_138);
      }
      else
      {
        state = FUN_001b1bd8(value, *((u32 *) (((u8 *) value) + 0x138)));
      }
      if (state < 0)
      {
        FUN_0031c7a4(aux_ptr, call_result);
        result = 0;
      }
      else
      {
        FUN_0031c7a4(aux_ptr, state);
        result = 1;
      }
    }
    state = FUN_192f_001b1e10(value);
    if (state != 0)
    {
      FUN_4ec1_00165b98(state, frame.slot_40, &frame.slot_3c, frame.slot_38, &frame.slot_34);
      if (frame.slot_3c < value->f32_160)
      {
        FUN_8808_00165b98(value->u32_120, frame.slot_30, &frame.slot_2c, frame.slot_28, frame.slot_24);
        value->u32_16c = 0;
        value->f32_170 = frame.slot_2c;
        value->u32_168 = 0;
        value->f32_174 = GenAddF(GenSubF(value->f32_160, frame.slot_3c), frame.slot_2c);
      }
      else
      {
        if (GenAddF(frame.slot_3c, frame.slot_34) <= value->f32_164)
        {
          return result;
        }
        FUN_8808_00165b98(value->u32_120, frame.slot_30, &frame.slot_2c, frame.slot_28, frame.slot_24);
        value->f32_170 = frame.slot_2c;
        value->u32_16c = 0;
        value->u32_168 = 0;
        value->f32_174 = GenSubF(frame.slot_2c, GenSubF(GenAddF(frame.slot_3c, frame.slot_34), value->f32_164));
      }
    }
  }
  return result;
}
