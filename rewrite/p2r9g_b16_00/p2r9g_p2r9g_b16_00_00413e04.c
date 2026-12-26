/* GT PSP EBOOT 0x00413e04 - leaf helper */
#include "p2r9g_b16_00.h"
#include "../include/gt_fpu.h"
void p2r9g_p2r9g_b16_00_00413e04(Arg0Object_918f63 *object, u32 *object2, u32 *object3, Arg3Object_751e55 *object4)
{
  Frame_00413e04 frame;
  void *aux_ptr;
  float value_f;
  LocalView_p2r9g_b16_00_00413e04_ptr *object_ptr;
  s32 offset;
  s32 delta;
  float scale_f;
  float ratio_f;
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  void *cursor;
  u8 *object_bytes = (u8 *) object;
  GT_STORE_P(frame.slot_54 , (void *) (&object4->u32_3c));
  GT_STORE_P(frame.slot_58 , (void *) (&object4->f32_24));
  frame.slot_bc = object4->u32_0;
  frame.slot_b8 = object4->f32_4;
  frame.slot_b4 = object4->f32_8;
  frame.slot_b0 = object4->f32_c;
  frame.slot_94 = object4->u32_28;
  frame.slot_90 = object4->u32_2c;
  frame.slot_8c = object4->u32_30;
  frame.slot_ac = object4->u8_10;
  frame.slot_88 = object4->u32_34;
  frame.slot_ab = object4->u8_11;
  frame.slot_a8 = object4->f32_14;
  frame.slot_a4 = object4->f32_18;
  frame.slot_a0 = object4->f32_1c;
  frame.slot_9c = object4->f32_20;
  frame.slot_98 = object4->f32_24;
  frame.slot_84 = object4->u32_38;
  cursor = (void *) ((__INTPTR_TYPE__) ((object4->u32_40 - object4->u32_3c) & 0xfffffff0));
  frame.slot_80 = 0;
  frame.slot_7c = 0;
  frame.slot_78 = 0;
  GT_STORE_P(frame.slot_64 , (void *) object2);
  GT_STORE_P(frame.slot_60 , (void *) object3);
  frame.slot_80 = FUN_00257c20(cursor, 4);
  frame.slot_78 = (s32) ((__INTPTR_TYPE__) (frame.slot_80 + cursor));
  frame.slot_7c = frame.slot_80;
  frame.slot_7c = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object4->voidptr_3c), (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_54)[1]), frame.slot_80, frame.slot_247);
  frame.slot_5c = ((s32) ((u32) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b16_00_00413e04_ptr, frame.slot_64)) - object_bytes) >> 2) * 0xba2e8ba3u));
  frame.slot_74 = object4->u32_48;
  if (1 < frame.slot_5c)
  {
    offset = (frame.slot_5c + (-2)) / 2;
    object_ptr = ((void *) object) + ((offset * 0xb) * 4);
    delta = 0;
    while (1)
    {
      frame.slot_214 = object_ptr->u32_4;
      frame.slot_218 = object_ptr->u32_0;
      frame.slot_210 = gt_fpu_bits(object_ptr->f32_8);
      frame.slot_20c = gt_fpu_bits(object_ptr->f32_c);
      frame.slot_204 = gt_fpu_bits(object_ptr->f32_14);
      frame.slot_200 = gt_fpu_bits(object_ptr->f32_18);
      frame.slot_208 = gt_fpu_bits(object_ptr->f32_10);
      frame.slot_1fc = gt_fpu_bits(object_ptr->f32_1c);
      frame.slot_1f0 = gt_fpu_bits(object_ptr->f32_28);
      frame.slot_1f4 = gt_fpu_bits(object_ptr->f32_24);
      frame.slot_1f8 = gt_fpu_bits(object_ptr->f32_20);
      frame.slot_1a0 = frame.slot_bc;
      frame.slot_19c = frame.slot_b8;
      frame.slot_198 = frame.slot_b4;
      frame.slot_194 = frame.slot_b0;
      frame.slot_190 = frame.slot_ac;
      frame.slot_18f = frame.slot_ab;
      frame.slot_18c = frame.slot_a8;
      frame.slot_188 = frame.slot_a4;
      frame.slot_184 = frame.slot_a0;
      frame.slot_180 = frame.slot_9c;
      cursor = (void *) ((__INTPTR_TYPE__) ((frame.slot_7c - frame.slot_80) & 0xfffffff0));
      frame.slot_17c = frame.slot_98;
      frame.slot_178 = frame.slot_94;
      frame.slot_174 = frame.slot_90;
      frame.slot_170 = frame.slot_8c;
      frame.slot_168 = frame.slot_84;
      frame.slot_16c = frame.slot_88;
      frame.slot_164 = 0;
      frame.slot_160 = 0;
      frame.slot_15c = 0;
      frame.slot_164 = FUN_00257c20(cursor, 4);
      frame.slot_15c = (s32) ((__INTPTR_TYPE__) (frame.slot_164 + cursor));
      frame.slot_160 = frame.slot_164;
      frame.slot_160 = FUN_00411f9c(frame.slot_80, frame.slot_7c, frame.slot_164, &frame.slot_248);
      frame.slot_158 = frame.slot_74;
      FUN_f908_004134d4(object, offset - delta, frame.slot_5c, &frame.slot_218, &frame.slot_1a0);
      FUN_003f1b28(frame.slot_164, frame.slot_160, &frame.slot_249);
      if (frame.slot_164 != 0)
      {
        thunk_FUN_00331254(frame.slot_164, ((frame.slot_15c - frame.slot_164) >> 4) << 4, 4);
      }
      object_ptr = ((void *) object_ptr) + (-44);
      if (offset == delta)
        break;
      delta = delta + 1;
    }

  }
  FUN_003f1b28(frame.slot_80, frame.slot_7c, &frame.slot_24a);
  if (frame.slot_80 != 0)
  {
    thunk_FUN_00331254(frame.slot_80, ((frame.slot_78 - frame.slot_80) >> 4) << 4, 4);
  }
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00413e04_ptr, frame.slot_64)) < ((void *) GT_LOAD_P(u32, frame.slot_60)))
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00413e04_ptr, frame.slot_64);
    do
    {
      offset = FUN_00211d54(object4, object_ptr, object);
      if (offset != 0)
      {
        frame.slot_6c = object_ptr->u32_4;
        frame.slot_f4 = object4->f32_14;
        frame.slot_f0 = object4->f32_18;
        GT_STORE_P(frame.slot_e0 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[1]));
        frame.slot_ec = object4->f32_1c;
        frame.slot_e8 = object4->f32_20;
        frame.slot_e4 = object4->f32_24;
        frame.slot_104 = object4->f32_4;
        frame.slot_100 = object4->f32_8;
        frame.slot_fc = object4->f32_c;
        frame.slot_108 = object4->u32_0;
        frame.slot_f7 = object4->u8_11;
        frame.slot_f8 = object4->u8_10;
        frame.slot_68 = gt_fpu_bits(object_ptr->f32_28);
        token = gt_fpu_bits(object_ptr->f32_8);
        code_word = gt_fpu_bits(object_ptr->f32_18);
        value = gt_fpu_bits(object_ptr->f32_c);
        word = gt_fpu_bits(object_ptr->f32_10);
        data_word = gt_fpu_bits(object_ptr->f32_1c);
        bits = gt_fpu_bits(object_ptr->f32_20);
        field_value = gt_fpu_bits(object_ptr->f32_14);
        raw_word = gt_fpu_bits(object_ptr->f32_24);
        frame.slot_70 = object_ptr->u32_0;
        GT_STORE_P(frame.slot_dc , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[2]));
        GT_STORE_P(frame.slot_d8 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[3]));
        frame.slot_d4 = object4->u32_34;
        frame.slot_d0 = object4->u32_38;
        cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((u32 *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_54)[1])) - (object4->u32_3c * 4))))) & 0xfffffff0));
        frame.slot_cc = 0;
        frame.slot_c8 = 0;
        frame.slot_c4 = 0;
        frame.slot_cc = FUN_00257c20(cursor, 4);
        frame.slot_c4 = (s32) ((__INTPTR_TYPE__) (frame.slot_cc + cursor));
        frame.slot_c8 = frame.slot_cc;
        frame.slot_c8 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object4->voidptr_3c), (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_54)[1]), frame.slot_cc, &frame.slot_24b);
        frame.slot_c0 = object4->u32_48;
        value_f = GenBitsF32((u32) object->u32_4);
        object_ptr->u32_0 = object->u32_0;
        object_ptr->u32_4 = gt_fpu_bits(value_f);
        if ((&object_ptr->f32_8) != (&object->f32_8))
        {
          ratio_f = object->f32_c;
          scale_f = object->f32_10;
          value_f = object->f32_14;
          object_ptr->f32_8 = object->f32_8;
          object_ptr->f32_14 = value_f;
          object_ptr->f32_c = ratio_f;
          object_ptr->f32_10 = scale_f;
        }
        if (((void *) (((u8 *) object_ptr) + 24)) == ((Arg0Object_918f63 *) (object_bytes + 24)))
        {
          value_f = GenBitsF32((u32) object->u32_28);
        }
        else
        {
          ratio_f = object->f32_1c;
          scale_f = object->f32_20;
          value_f = object->f32_24;
          object_ptr->f32_18 = object->f32_18;
          object_ptr->f32_24 = value_f;
          object_ptr->f32_1c = ratio_f;
          object_ptr->f32_20 = scale_f;
          value_f = GenBitsF32((u32) object->u32_28);
        }
        object_ptr->f32_28 = value_f;
        frame.slot_1e8 = frame.slot_104;
        frame.slot_244 = frame.slot_70;
        frame.slot_1e4 = frame.slot_100;
        frame.slot_1e0 = frame.slot_fc;
        frame.slot_1ec = frame.slot_108;
        frame.slot_1db = frame.slot_f7;
        frame.slot_1d8 = frame.slot_f4;
        frame.slot_1d4 = frame.slot_f0;
        frame.slot_1dc = frame.slot_f8;
        frame.slot_1d0 = frame.slot_ec;
        frame.slot_1cc = frame.slot_e8;
        frame.slot_240 = frame.slot_6c;
        frame.slot_1c8 = frame.slot_e4;
        GT_STORE_P(frame.slot_1c4 , (void *) GT_LOAD_P(void, frame.slot_e0));
        cursor = (void *) ((__INTPTR_TYPE__) ((frame.slot_c8 - frame.slot_cc) & 0xfffffff0));
        frame.slot_21c = frame.slot_68;
        GT_STORE_P(frame.slot_1c0 , (void *) GT_LOAD_P(void, frame.slot_dc));
        GT_STORE_P(frame.slot_1bc , (void *) GT_LOAD_P(void, frame.slot_d8));
        frame.slot_1b4 = frame.slot_d0;
        frame.slot_1b8 = frame.slot_d4;
        frame.slot_1b0 = 0;
        frame.slot_1ac = 0;
        frame.slot_1a8 = 0;
        frame.slot_23c = token;
        frame.slot_238 = value;
        frame.slot_234 = word;
        frame.slot_230 = field_value;
        frame.slot_22c = code_word;
        frame.slot_228 = data_word;
        frame.slot_224 = bits;
        frame.slot_220 = raw_word;
        frame.slot_1b0 = FUN_00257c20(cursor, 4);
        frame.slot_1a8 = (s32) ((__INTPTR_TYPE__) (frame.slot_1b0 + cursor));
        frame.slot_1ac = frame.slot_1b0;
        frame.slot_1ac = FUN_00411f9c(frame.slot_cc, frame.slot_c8, frame.slot_1b0, &frame.slot_24c);
        frame.slot_1a4 = frame.slot_c0;
        FUN_f908_004134d4(object, 0, frame.slot_5c, &frame.slot_244, &frame.slot_1ec);
        FUN_003f1b28(frame.slot_1b0, frame.slot_1ac, &frame.slot_24d);
        if (frame.slot_1b0 != 0)
        {
          thunk_FUN_00331254(frame.slot_1b0, ((frame.slot_1a8 - frame.slot_1b0) >> 4) << 4, 4);
        }
        FUN_003f1b28(frame.slot_cc, frame.slot_c8, &frame.slot_24e);
        if (frame.slot_cc != 0)
        {
          thunk_FUN_00331254(frame.slot_cc, ((frame.slot_c4 - frame.slot_cc) >> 4) << 4, 4);
        }
      }
      object_ptr = (LocalView_p2r9g_b16_00_00413e04_ptr *) (((u8 *) object_ptr) + 44);
    }
    while (((void *) object_ptr) < ((void *) GT_LOAD_P(u32, frame.slot_60)));
  }
  GT_STORE_P(frame.slot_12c , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[1]));
  frame.slot_140 = object4->f32_14;
  GT_STORE_P(frame.slot_124 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[3]));
  frame.slot_13c = object4->f32_18;
  frame.slot_130 = object4->f32_24;
  GT_STORE_P(frame.slot_128 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[2]));
  frame.slot_134 = object4->f32_20;
  frame.slot_138 = object4->f32_1c;
  frame.slot_150 = object4->f32_4;
  frame.slot_14c = object4->f32_8;
  frame.slot_148 = object4->f32_c;
  frame.slot_154 = object4->u32_0;
  frame.slot_143 = object4->u8_11;
  frame.slot_120 = object4->u32_34;
  frame.slot_11c = object4->u32_38;
  frame.slot_144 = object4->u8_10;
  cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((u32 *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_54)[1])) - (object4->u32_3c * 4))))) & 0xfffffff0));
  frame.slot_118 = 0;
  frame.slot_114 = 0;
  frame.slot_110 = 0;
  frame.slot_118 = FUN_00257c20(cursor, 4);
  frame.slot_110 = (s32) ((__INTPTR_TYPE__) (frame.slot_118 + cursor));
  frame.slot_114 = frame.slot_118;
  frame.slot_114 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object4->voidptr_3c), (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_54)[1]), frame.slot_118, &frame.slot_24f);
  frame.slot_10c = object4->u32_48;
  FUN_004138b0(object, GT_LOAD_P(LocalView_p2r9g_b16_00_00413e04_ptr, frame.slot_64), &frame.slot_154);
  FUN_003f1b28(frame.slot_118, frame.slot_114, &frame.slot_250);
  if (frame.slot_118 != 0)
  {
    thunk_FUN_00331254(frame.slot_118, ((frame.slot_110 - frame.slot_118) >> 4) << 4, 4);
  }
  return;
}
