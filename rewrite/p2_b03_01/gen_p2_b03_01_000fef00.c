/* GT PSP EBOOT 0x000fef00 - leaf helper */
#include "p2_b03_01.h"
Arg1Object_0067b6 *gen_p2_b03_01_000fef00(float fvalue, Arg1Object_0067b6 *object2, Arg2Object_0d0183 *value3, void *value4)
{
  Frame_000fef00 frame;
  float *aux_ptr;
  s32 result;
  s32 offset;
  s32 state;
  s32 delta;
  s32 distance;
  u32 stride;
  if ((fvalue <= 0.0f) || (value3->f32_14 < fvalue))
  {
    FUN_33d3_00375bac(frame.slot_7c, value4, 0xc);
    frame.slot_78 = GenAddF(frame.slot_78, 0.5f);
    frame.slot_3c = 0xffffffff;
    frame.slot_40 = 0;
    FUN_6016_000fe554(value3, frame.slot_70, frame.slot_7c);
    frame.slot_8c = frame.slot_40;
    frame.slot_88 = frame.slot_3c;
    frame.slot_84 = (float) FUN_315b_000fe65c(value3, frame.slot_7c, &frame.slot_8c);
    if (frame.slot_84 < 0.0f)
    {
      object2->f32_0 = 0.0f;
      object2->f32_4 = -1.0f;
      return object2;
    }
    frame.slot_90 = 0.0f;
    aux_ptr = &frame.slot_84;
    if (frame.slot_84 <= 0.0f)
    {
      aux_ptr = &frame.slot_90;
    }
    fvalue = *aux_ptr;
  }
  result = FUN_000fcf94(fvalue, value3);
  delta = value3->s32_54;
  if (0 < delta)
  {
    stride = 0;
    distance = result;
    do
    {
      offset = distance - stride;
      distance = result;
      if ((stride & 1) == 0)
      {
        distance = offset;
      }
      result = distance + delta;
      if ((-1) < distance)
      {
        result = distance;
      }
      stride = stride + 1;
      offset = 0;
      state = GenSrem(result, delta) + 1;
      if (delta != state)
      {
        offset = state * 0x28;
      }
      FUN_000fec00(&frame.slot_84, value3, value4, (void *) (((u8 *) GT_LOAD_P(void, value3->voidptr_58)) + (GenSrem(result, delta) * 0x28)), (void *) (((u8 *) GT_LOAD_P(void, value3->voidptr_58)) + offset));
      if (0.0f <= frame.slot_80)
      {
        object2->f32_4 = frame.slot_80;
        object2->f32_0 = frame.slot_84;
        return object2;
      }
      delta = value3->s32_54;
      result = distance + stride;
    }
    while (((s32) stride) < delta);
  }
  object2->f32_4 = -1.0f;
  object2->f32_0 = 0.0f;
  return object2;
}
