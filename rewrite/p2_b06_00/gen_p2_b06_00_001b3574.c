/* GT PSP EBOOT 0x001b3574 - leaf helper */
#include "p2_b06_00.h"
s32 gen_p2_b06_00_001b3574(Arg0Object_4e9ee2 *value, u32 value2)
{
  Frame_001b3574 frame;
  s32 state;
  u32 result;
  LocalView_p2_b06_00_001b3574_ptr *object_ptr;
  float value_f;
  float scale_f;
  u64 call_result;
  FUN_00232c3c(&frame.slot_78);
  if (frame.slot_78 == 0)
  {
    FUN_00257b7c(gen_str_004a1910);
  }
  FUN_00230da8(frame.slot_78, gen_str_004a1918);
  FUN_4202_002579ec(&frame.slot_78);
  if (((value->u32_60 & 4) != 0) && (value->s32_12c != 0))
  {
    FUN_00272aa0(frame.slot_74);
    FUN_00272aa0(&frame.slot_70);
    frame.slot_80 = value2;
    thunk_FUN_6c6e_00272aac(&frame.slot_7c, &frame.slot_80);
    if ((&frame.slot_70) != (&frame.slot_7c))
    {
      FUN_00257ad8(&frame.slot_70, frame.slot_7c);
    }
    FUN_002579ec(&frame.slot_7c);
    object_ptr = GT_LOAD_P(void, value->voidptr_12c);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1908);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(Vcall_001b3574_1, GT_LOAD_P(Vtable_001b3574_ptr, object_ptr->ptr_0)->ptr_cc)(object_ptr, frame.slot_74, 1, &frame.slot_70);
    FUN_002579ec(&frame.slot_70);
    FUN_002579ec(frame.slot_74);
  }
  FUN_91ba_0016635c(value, 0, 0, &frame.slot_68, 0);
  scale_f = frame.slot_68;
  value_f = (float) FUN_001b3378(value);
  value->f32_154 = value_f;
  frame.slot_6c = frame.slot_68;
  frame.slot_68 = value_f;
  FUN_09db_001669c4(value->u32_124, 0, 0, &frame.slot_6c, &frame.slot_68);
  FUN_001664e0(value->u32_124);
  frame.slot_6c = scale_f;
  FUN_eb85_001669c4(value->u32_120, 0, 0, &frame.slot_6c, 0);
  state = FUN_192f_001b1e10(value);
  if (state == 0)
    goto label_1;
  result = FUN_192f_001b94dc(value);
  FUN_4ec1_00165b98(result, frame.slot_5c, &frame.slot_58, frame.slot_54, &frame.slot_50);
  value->f32_164 = GenAddF(GenAddF(frame.slot_58, frame.slot_50), GenDivF(frame.slot_50, -20.0f));
  value->f32_160 = GenAddF(GenDivF(frame.slot_50, 20.0f), frame.slot_58);
  FUN_ff89_0016635c(state, 0, frame.slot_48, 0, 0);
  frame.slot_48[0] = GenNegF(frame.slot_48[0]);
  FUN_001669c4(value->u32_120, 0, frame.slot_48, 0, 0);
  FUN_000c_00165b98(value->u32_120, &frame.slot_6c, &frame.slot_68, &frame.slot_64, &frame.slot_60);
  if (GenAddF(frame.slot_50, GenMulF(GenDivF(frame.slot_50, 20.0f), -2.0f)) < value->f32_154)
  {
    value->u32_16c = 0;
    value->f32_170 = frame.slot_68;
    value->f32_174 = frame.slot_68;
    value->u8_159 = 1;
    value->u32_168 = 0;
  }
  else
  {
    scale_f = GenAddF(value->f32_154, frame.slot_68);
    if (frame.slot_68 < value->f32_160)
    {
      frame.slot_68 = value->f32_160;
      label_2:
      result = value->u32_120;

    }
    else
    {
      if (value->f32_164 < scale_f)
      {
        frame.slot_68 = GenSubF(frame.slot_68, GenSubF(scale_f, value->f32_164));
        goto label_2;
      }
      result = value->u32_120;
    }
    frame.slot_4c = frame.slot_6c;
    frame.slot_48[0] = frame.slot_68;
    FUN_5eb6_00165d2c(result, &frame.slot_4c, frame.slot_48, 0, 0);
  }
  if (value->s32_128 != 0)
  {
    FUN_000c_0016635c(value->u32_124, &frame.slot_6c, &frame.slot_68, &frame.slot_64, &frame.slot_60);
    result = value->u32_128;
    call_result = FUN_e041_0036cf28(GenBitsF32(frame.slot_64));
    call_result = FUN_0036d328((s32) call_result, (s32) (((u64) call_result) >> 0x20), 0, 0x40200000);
    call_result = FUN_0036d2b0((s32) call_result, (s32) (((u64) call_result) >> 0x20), 0, 0x403c0000);
    frame.slot_48[0] = (float) FUN_9332_0036dec8((s32) call_result, (s32) (((u64) call_result) >> 0x20));
    frame.slot_4c = GenAddF(frame.slot_60, 8.0f);
    frame.slot_48[2] = 0.0f;
    frame.slot_48[1] = 0.0f;
    FUN_5a84_001669c4(result, (float *) (((u8 *) frame.slot_48) + 8), (float *) (((u8 *) frame.slot_48) + 4), frame.slot_48, &frame.slot_4c);
  }
  label_1:
  value->u8_158 = 1;

  value->u32_15c = value->u32_138;
  FUN_00163538(0, value->u32_120);
  FUN_0ea4_001a7114(value2, value->u32_120);
  thunk_FUN_003559e0(1);
  return FUN_f4d7_001b201c(value, value2);
}
