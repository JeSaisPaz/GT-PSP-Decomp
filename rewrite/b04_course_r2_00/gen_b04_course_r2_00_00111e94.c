/* GT PSP EBOOT 0x00111e94 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00111e94(Arg0Object_48825a *value, void *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  Frame_00111e94 frame;
  void *aux_ptr;
  LocalView_b04_course_r2_00_00111e94_ptr *object_ptr;
  s32 offset;
  u32 word;
  float value_f;
  word = 0;
  if (value3 == '\0')
  {
    word = 0x3f800000;
  }
  value->f32_c = GenBitsF32((u32) word);
  value->f32_1c = GenBitsF32((u32) 0);
  value->f32_2c = GenBitsF32((u32) 0);
  if (value3 == '\0')
  {
    return;
  }
  offset = 0;
  object_ptr = (void *) frame.slot_48;
  aux_ptr = value;
  do
  {
    aux_ptr = ((u8 *) aux_ptr) + 0x10;
    frame.slot_50 = 0;
    offset = offset + 1;
    frame.slot_4c = 0xffffffff;
    value_f = (float) FUN_000f7a1c(value2, aux_ptr, &frame.slot_50);
    object_ptr->s8_0 = value_f != 0.0f;
    object_ptr->f32_4 = value_f;
    object_ptr = ((void *) object_ptr) + 8;
  }
  while (offset != 2);
  if (frame.slot_48[0] == '\0')
  {
    return;
  }
  if (frame.slot_40 == '\0')
  {
    return;
  }
  if (frame.slot_3c < frame.slot_44)
  {
    value_f = (float) FUN_000f7028(value2);
    if (GenMulF(value_f, 0.5f) <= GenSubF(frame.slot_44, frame.slot_3c))
    {
      value->f32_2c = frame.slot_3c;
      goto label_1;
    }
  }
  else
  {
    if (frame.slot_3c <= frame.slot_44)
    {
      value->f32_2c = frame.slot_3c;
      goto label_1;
    }
    value_f = (float) FUN_000f7028(value2);
    if (GenSubF(frame.slot_3c, frame.slot_44) <= GenMulF(value_f, 0.5f))
    {
      value->f32_2c = frame.slot_3c;
      goto label_1;
    }
  }
  value->f32_2c = frame.slot_44;
  frame.slot_44 = frame.slot_3c;
  label_1:
  value->f32_1c = frame.slot_44;

  return;
}
