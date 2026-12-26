/* GT PSP EBOOT 0x004138b0 - leaf helper */
#include "p2r9g_b16_00.h"
#include "../include/gt_fpu.h"
void p2r9g_p2r9g_b16_00_004138b0(Arg0Object_918f63 *object, u8 *value2, Arg2Object_da9626 *object3)
{
  Frame_004138b0 frame;
  void *aux_ptr;
  float value_f;
  s32 word;
  float *cursor;
  float scale_f;
  float ratio_f;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  u32 payload;
  void *scan_ptr;
  GT_STORE_P(frame.slot_54 , (void *) (&object3->f32_14));
  cursor = (void *) (value2 + (-4));
  GT_STORE_P(frame.slot_58 , (void *) (&object3->f32_24));
  GT_STORE_P(frame.slot_5c , (void *) (&object3->u32_3c));
  frame.slot_6c = value2 - ((u8 *) object);
  frame.slot_70 = frame.slot_6c;
  for (; frame.slot_70 = frame.slot_70 + (-0x2c), 1 < (((s32) ((u32) (frame.slot_6c >> 2) * 0xba2e8ba3u))); frame.slot_6c = frame.slot_6c + (-0x2c))
  {
    frame.slot_b0 = object3->f32_14;
    frame.slot_a0 = object3->f32_24;
    frame.slot_b8 = object3->f32_c;
    GT_STORE_P(frame.slot_ac , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_54)[1]));
    GT_STORE_P(frame.slot_a8 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_54)[2]));
    GT_STORE_P(frame.slot_a4 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_54)[3]));
    frame.slot_8c = object3->u32_38;
    frame.slot_c0 = object3->f32_4;
    GT_STORE_P(frame.slot_9c , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[1]));
    GT_STORE_P(frame.slot_94 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[3]));
    GT_STORE_P(frame.slot_98 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_58)[2]));
    frame.slot_bc = object3->f32_8;
    frame.slot_c4 = object3->u32_0;
    frame.slot_b3 = object3->u8_11;
    frame.slot_90 = object3->u32_34;
    frame.slot_b4 = object3->u8_10;
    scan_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((u32 *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_5c)[1])) - (object3->u32_3c * 4))))) & 0xfffffff0));
    frame.slot_88 = 0;
    frame.slot_84 = 0;
    frame.slot_80 = 0;
    frame.slot_88 = FUN_00257c20(scan_ptr, 4);
    frame.slot_80 = (s32) ((__INTPTR_TYPE__) (frame.slot_88 + scan_ptr));
    frame.slot_84 = frame.slot_88;
    frame.slot_84 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object3->voidptr_3c), (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_5c)[1]), frame.slot_88, frame.slot_18b);
    frame.slot_7c = object3->u32_48;
    frame.slot_68 = gt_fpu_bits(cursor[-10]);
    frame.slot_64 = gt_fpu_bits(cursor[-9]);
    frame.slot_60 = gt_fpu_bits(*cursor);
    field_value = *((u32 *) (value2 + (-0x24)));
    token = *((u32 *) (value2 + (-0x14)));
    frame.slot_fc = frame.slot_b0;
    code_word = *((u32 *) (value2 + (-0x20)));
    payload = *((u32 *) (value2 + (-0x10)));
    GT_STORE_P(frame.slot_f8 , (void *) GT_LOAD_P(void, frame.slot_ac));
    bits = *((u32 *) (value2 + (-0x1c)));
    raw_word = *((u32 *) (value2 + (-0xc)));
    GT_STORE_P(frame.slot_f4 , (void *) GT_LOAD_P(void, frame.slot_a8));
    data_word = *((u32 *) (value2 + (-0x18)));
    value = *((u32 *) (value2 + (-8)));
    frame.slot_110 = frame.slot_c4;
    frame.slot_10c = frame.slot_c0;
    frame.slot_108 = frame.slot_bc;
    frame.slot_104 = frame.slot_b8;
    frame.slot_100 = frame.slot_b4;
    frame.slot_ff = frame.slot_b3;
    GT_STORE_P(frame.slot_f0 , (void *) GT_LOAD_P(void, frame.slot_a4));
    scan_ptr = (void *) ((__INTPTR_TYPE__) ((frame.slot_84 - frame.slot_88) & 0xfffffff0));
    GT_STORE_P(frame.slot_e8 , (void *) GT_LOAD_P(void, frame.slot_9c));
    frame.slot_ec = frame.slot_a0;
    frame.slot_d8 = frame.slot_8c;
    GT_STORE_P(frame.slot_e4 , (void *) GT_LOAD_P(void, frame.slot_98));
    GT_STORE_P(frame.slot_e0 , (void *) GT_LOAD_P(void, frame.slot_94));
    frame.slot_dc = frame.slot_90;
    frame.slot_d4 = 0;
    frame.slot_d0 = 0;
    frame.slot_cc = 0;
    frame.slot_d4 = FUN_00257c20(scan_ptr, 4);
    frame.slot_cc = (s32) ((__INTPTR_TYPE__) (frame.slot_d4 + scan_ptr));
    frame.slot_d0 = frame.slot_d4;
    frame.slot_d0 = FUN_00411f9c(frame.slot_88, frame.slot_84, frame.slot_d4, &frame.slot_18c);
    frame.slot_c8 = frame.slot_7c;
    value_f = GenBitsF32((u32) object->u32_4);
    cursor[-10] = gt_fpu_from_bits(object->u32_0);
    cursor[-9] = value_f;
    if (((void *) (value2 + (-0x24))) != (&object->f32_8))
    {
      ratio_f = object->f32_c;
      scale_f = object->f32_10;
      value_f = object->f32_14;
      *((u32 *) (value2 + (-0x24))) = gt_fpu_bits(object->f32_8);
      *((u32 *) (value2 + (-0x18))) = gt_fpu_bits(value_f);
      *((u32 *) (value2 + (-0x20))) = gt_fpu_bits(ratio_f);
      *((u32 *) (value2 + (-0x1c))) = gt_fpu_bits(scale_f);
    }
    if (((void *) (value2 + (-0x14))) == (&object->f32_18))
    {
      value_f = GenBitsF32((u32) object->u32_28);
    }
    else
    {
      ratio_f = object->f32_1c;
      scale_f = object->f32_20;
      value_f = object->f32_24;
      *((u32 *) (value2 + (-0x14))) = gt_fpu_bits(object->f32_18);
      *((u32 *) (value2 + (-8))) = gt_fpu_bits(value_f);
      *((u32 *) (value2 + (-0x10))) = gt_fpu_bits(ratio_f);
      *((u32 *) (value2 + (-0xc))) = gt_fpu_bits(scale_f);
      value_f = GenBitsF32((u32) object->u32_28);
    }
    *cursor = value_f;
    word = frame.slot_70 >> 2;
    frame.slot_158 = frame.slot_10c;
    frame.slot_154 = frame.slot_108;
    frame.slot_150 = frame.slot_104;
    frame.slot_15c = frame.slot_110;
    frame.slot_14b = frame.slot_ff;
    frame.slot_148 = frame.slot_fc;
    GT_STORE_P(frame.slot_144 , (void *) GT_LOAD_P(void, frame.slot_f8));
    frame.slot_188 = frame.slot_68;
    frame.slot_14c = frame.slot_100;
    GT_STORE_P(frame.slot_140 , (void *) GT_LOAD_P(void, frame.slot_f4));
    GT_STORE_P(frame.slot_13c , (void *) GT_LOAD_P(void, frame.slot_f0));
    frame.slot_184 = frame.slot_64;
    frame.slot_138 = frame.slot_ec;
    GT_STORE_P(frame.slot_134 , (void *) GT_LOAD_P(void, frame.slot_e8));
    scan_ptr = (void *) ((__INTPTR_TYPE__) ((frame.slot_d0 - frame.slot_d4) & 0xfffffff0));
    frame.slot_160 = frame.slot_60;
    GT_STORE_P(frame.slot_130 , (void *) GT_LOAD_P(void, frame.slot_e4));
    GT_STORE_P(frame.slot_12c , (void *) GT_LOAD_P(void, frame.slot_e0));
    frame.slot_124 = frame.slot_d8;
    frame.slot_128 = frame.slot_dc;
    frame.slot_120 = 0;
    frame.slot_11c = 0;
    frame.slot_118 = 0;
    frame.slot_180 = field_value;
    frame.slot_17c = code_word;
    frame.slot_178 = bits;
    frame.slot_174 = data_word;
    frame.slot_170 = token;
    frame.slot_16c = payload;
    frame.slot_168 = raw_word;
    frame.slot_164 = value;
    frame.slot_120 = FUN_00257c20(scan_ptr, 4);
    frame.slot_118 = (s32) ((__INTPTR_TYPE__) (frame.slot_120 + scan_ptr));
    frame.slot_11c = frame.slot_120;
    frame.slot_11c = FUN_00411f9c(frame.slot_d4, frame.slot_d0, frame.slot_120, &frame.slot_18d);
    frame.slot_114 = frame.slot_c8;
    FUN_004134d4(object, 0, word * (-0x45d1745d), &frame.slot_188, &frame.slot_15c);
    FUN_003f1b28(frame.slot_120, frame.slot_11c, &frame.slot_18e);
    if (frame.slot_120 != 0)
    {
      thunk_FUN_00331254(frame.slot_120, ((frame.slot_118 - frame.slot_120) >> 4) << 4, 4);
    }
    FUN_003f1b28(frame.slot_d4, frame.slot_d0, &frame.slot_18f);
    if (frame.slot_d4 != 0)
    {
      thunk_FUN_00331254(frame.slot_d4, ((frame.slot_cc - frame.slot_d4) >> 4) << 4, 4);
    }
    FUN_003f1b28(frame.slot_88, frame.slot_84, &frame.slot_190);
    if (frame.slot_88 != 0)
    {
      thunk_FUN_00331254(frame.slot_88, ((frame.slot_80 - frame.slot_88) >> 4) << 4, 4);
    }
    cursor = (void *) (((u8 *) cursor) + (-44));
    value2 = value2 + (-0x2c);
  }

  return;
}
