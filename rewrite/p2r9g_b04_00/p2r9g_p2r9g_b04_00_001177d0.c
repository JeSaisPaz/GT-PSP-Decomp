/* GT PSP EBOOT 0x001177d0 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_001177d0(Arg0Object_352db6 *value, Arg1Object_0b336e *value2)
{
  u64 pair_2c4;
  u64 pair_2b4;
  Frame_001177d0 frame;
  s32 offset;
  u32 result;
  LocalView_p2r9g_b04_00_001177d0_fval *object_ptr;
  LocalView_p2r9g_b04_00_001177d0_fval *item_ptr;
  s32 delta;
  void *aux_ptr;
  float *temp_ptr;
  float *call_ptr;
  float value_f;
  u32 call_result;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  u64 out_value;
  u64 status_value;
  u32 *data_ptr;
  u8 *value2_bytes = (u8 *) value2;
  u8 *value_bytes = (u8 *) value;
  FUN_001168f0(value, value2, GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001177d0_1, value->ptr_8));
  FUN_1eba_0034a648(value2);
  temp_ptr = &value2->f32_50;
  if (value->u8_28 != '\0')
  {
    FUN_00122384(value2->f32_50, ((void *) value) + 0x2c);
    FUN_00122384(value2->f32_54, ((void *) value) + 0x58);
    FUN_00122384(value2->f32_58, ((void *) value) + 0x84);
    value->f32_b0 = value2->f32_50;
    value->f32_b4 = value2->f32_54;
    value->f32_b8 = value2->f32_58;
    value->f32_bc = value2->f32_5c;
    value->u8_28 = 0;
  }
  aux_ptr = &value->f32_b0;
  frame.slot_e8 = value2->f32_48;
  frame.slot_f0 = value2->f32_40;
  frame.slot_ec = value2->f32_44;
  GT_STORE_P(frame.slot_4c , &value2->f32_44);
  GT_STORE_P(frame.slot_50 , (float *) (value2_bytes + 0x48));
  call_ptr = (void *) (value2_bytes + 0x40);
  frame.slot_e4 = 0x3f800000;
  frame.slot_120 = 1.0f;
  frame.slot_110 = 0;
  frame.slot_100 = 0.0f;
  frame.slot_11c = 0.0f;
  frame.slot_10c = 0x3f800000;
  frame.slot_fc = GenBitsF32((u32) 0);
  frame.slot_118 = 0;
  frame.slot_108 = 0;
  frame.slot_f8 = 1.0f;
  frame.slot_114 = 0;
  frame.slot_104 = 0.0f;
  frame.slot_f4 = 0;
  FUN_0034a9d4(value2, &frame.slot_120);
  delta = 0;
  offset = 0;
  do
  {
    object_ptr = (void *) (((u8 *) aux_ptr) + offset);
    value_f = object_ptr->f32_0;
    if (3.1415927f < GenAbsF(GenSubF(*((float *) (((u8 *) temp_ptr) + offset)), value_f)))
    {
      if ((*((float *) (((u8 *) temp_ptr) + offset))) < 0.0f)
      {
        object_ptr->f32_0 = GenSubF(value_f, 6.2831855f);
      }
      else
      {
        object_ptr->f32_0 = GenAddF(value_f, 6.2831855f);
      }
    }
    delta = delta + 1;
    offset = delta * 4;
  }
  while (delta != 3);
  frame.slot_1d0 = value2->f32_58;
  frame.slot_1cc = value2->f32_5c;
  frame.slot_1d8 = *temp_ptr;
  frame.slot_1d4 = value2->f32_54;
  value_f = 0.0f;
  FUN_6769_003468d4(&frame.slot_1d8, &frame.slot_1d8, aux_ptr);
  frame.slot_1c8 = frame.slot_1d8;
  frame.slot_1c4 = frame.slot_1d4;
  frame.slot_1c0 = frame.slot_1d0;
  frame.slot_1bc = frame.slot_1cc;
  FUN_003466a0(value->f32_c0, &frame.slot_1c8);
  FUN_50e3_00346890(aux_ptr, aux_ptr, &frame.slot_1c8);
  frame.slot_26c = (float) FUN_00122784(*temp_ptr, (Arg0Object_352db6 *) (value_bytes + 0x2c));
  frame.slot_268 = value->f32_b4;
  frame.slot_264 = (float) FUN_00122784(value2->f32_58, (Arg0Object_352db6 *) (value_bytes + 0x84));
  FUN_c667_0034b3b0(frame.slot_268, value2);
  FUN_c667_0034b2e4(frame.slot_26c, value2);
  FUN_c667_0034b47c(frame.slot_264, value2);
  frame.slot_12c = '\0';
  frame.slot_158 = value_f;
  frame.slot_154 = value_f;
  frame.slot_150 = value_f;
  frame.slot_14c = value_f;
  frame.slot_148 = value_f;
  frame.slot_144 = value_f;
  if (value->f32_10 != value_f)
  {
    frame.slot_2a4 = value->f32_20;
    frame.slot_2a0 = value->f32_24;
    FUN_fix9bcbf0_0011764c(&frame.slot_278, value, &frame.slot_2a4);
    frame.slot_2a8 = value->f32_c;
    frame.slot_2ac = value->f32_10;
    frame.slot_260 = frame.slot_278;
    frame.slot_25c = frame.slot_274;
    frame.slot_258 = frame.slot_270;
    FUN_3a7d_fix7c5c6c_0011764c(&frame.slot_284, value, &frame.slot_2ac);
    frame.slot_254 = frame.slot_284;
    frame.slot_24c = frame.slot_27c;
    frame.slot_250 = frame.slot_280;
    FUN_000cf51c(&frame.slot_188, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001177d0_1, value->ptr_8)->voidptr_61c), &frame.slot_260, &frame.slot_254);
    frame.slot_158 = frame.slot_188;
    frame.slot_154 = frame.slot_184;
    frame.slot_150 = frame.slot_180;
    frame.slot_12c = frame.slot_15c;
    frame.slot_14c = frame.slot_17c;
    frame.slot_148 = frame.slot_178;
    frame.slot_144 = frame.slot_174;
    frame.slot_140 = frame.slot_170;
    frame.slot_13c = frame.slot_16c;
    frame.slot_138 = frame.slot_168;
    frame.slot_134 = frame.slot_164;
    frame.slot_130 = frame.slot_160;
    if (frame.slot_15c == '\x01')
    {
      frame.slot_290 = frame.slot_254;
      frame.slot_28c = frame.slot_250;
      frame.slot_288 = frame.slot_24c;
      FUN_00346a68(&frame.slot_290, &frame.slot_290, &frame.slot_140);
      frame.slot_23c = frame.slot_290;
      frame.slot_238 = frame.slot_28c;
      frame.slot_234 = frame.slot_288;
      FUN_0034a648(&frame.slot_e0);
      FUN_0034b47c(GenNegF(frame.slot_264), &frame.slot_e0);
      FUN_859a_0034b2e4(GenNegF(frame.slot_26c), &frame.slot_e0);
      FUN_0034b3b0(GenNegF(frame.slot_268), &frame.slot_e0);
      frame.slot_70 = GenNegF(*call_ptr);
      frame.slot_6c = GenNegF(*GT_LOAD_P(float, frame.slot_4c));
      frame.slot_68 = GenNegF(*GT_LOAD_P(float, frame.slot_50));
      frame.slot_a0 = 1.0f;
      frame.slot_8c = 0x3f800000;
      frame.slot_78 = 0x3f800000;
      frame.slot_64 = 0x3f800000;
      frame.slot_9c = value_f;
      frame.slot_98 = value_f;
      frame.slot_94 = value_f;
      frame.slot_90 = value_f;
      frame.slot_88 = value_f;
      frame.slot_84 = value_f;
      frame.slot_80 = value_f;
      frame.slot_7c = value_f;
      frame.slot_74 = value_f;
      FUN_0034a9d4(&frame.slot_e0, &frame.slot_a0);
      frame.slot_1b8 = frame.slot_23c;
      frame.slot_1b4 = frame.slot_238;
      frame.slot_1b0 = GenBitsF32((u32) frame.slot_234);
      frame.slot_1ac = 0x3f800000;
      FUN_00346774(frame.slot_1a8, &frame.slot_e0, &frame.slot_1b8);
    }
    frame.slot_70 = value->f32_10;
    frame.slot_a0 = 1.0f;
    frame.slot_90 = 0.0f;
    frame.slot_80 = 0.0f;
    frame.slot_9c = 0.0f;
    frame.slot_8c = 0x3f800000;
    frame.slot_7c = 0.0f;
    frame.slot_6c = 0.0f;
    frame.slot_98 = 0.0f;
    frame.slot_88 = 0.0f;
    frame.slot_78 = 0x3f800000;
    frame.slot_68 = 0.0f;
    frame.slot_94 = 0.0f;
    frame.slot_84 = 0.0f;
    frame.slot_74 = 0.0f;
    frame.slot_64 = 0x3f800000;
    FUN_0034a9d4(value2, &frame.slot_a0);
    frame.slot_ec = GenBitsF32((u32) 0xffffffff);
    frame.slot_f0 = GenBitsF32((u32) 0);
    frame.slot_1e8 = 0;
    frame.slot_1e4 = 0;
    frame.slot_1e0 = 0;
    frame.slot_1dc = 0x3f800000;
    FUN_00346774(call_ptr, value2, &frame.slot_1e8);
    frame.slot_248 = *call_ptr;
    frame.slot_244 = GenAddF(*GT_LOAD_P(float, frame.slot_4c), 100.0f);
    frame.slot_240 = *GT_LOAD_P(float, frame.slot_50);
    offset = FUN_fixc9b04e_000ced10(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001177d0_1, value->ptr_8)->voidptr_61c), &frame.slot_120, &frame.slot_248);
    if (offset != 0)
    {
      frame.slot_23c = frame.slot_120;
      frame.slot_238 = frame.slot_11c;
      frame.slot_234 = frame.slot_118;
      frame.slot_a0 = frame.slot_104;
      frame.slot_9c = frame.slot_100;
      frame.slot_98 = (float) frame.slot_fc;
      frame.slot_94 = frame.slot_f8;
      if (1.0f <= frame.slot_100)
      {
        frame.slot_18c = 1.0f;
        frame.slot_190 = 0.0f;
        frame.slot_194 = 0.0f;
        frame.slot_198 = 0.0f;
      }
      else
      {
        scale_f = GenSubF(1.0f, frame.slot_100);
        GT_STORE_P(frame.slot_2dc , (void *) (&frame.slot_a0));
        frame.slot_298 = 0x3f800000;
        value_f = GenSqrtF(GenMulF(GenAddF(frame.slot_100, 1.0f), 0.5f));
        frame.slot_29c = 0;
        frame.slot_294 = 0;
        frame.slot_2bc = FUN_003d8c84(&frame.slot_29c, &frame.slot_2dc, &frame.slot_1f8);
        frame.slot_60 = frame.slot_2bc;
        frame.slot_2d8 = FUN_003d8c98(&frame.slot_2bc);
        pair_2b4 = FUN_003d8ca0(GenSqrtF(GenMulF(scale_f, 0.5f)), &frame.slot_2d8);
        GT_STORE_P(frame.slot_2b4 , (LocalView_p2r9g_b04_00_001177d0_fval *) gt_ptr_from_u32((u32) pair_2b4));
        object_ptr = (void *) (GT_LOAD_P(float, *((GT_PTR32(float) *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_001177d0_fval, frame.slot_2b4)->voidptr_0))[1]))));
        frame.slot_230 = object_ptr->f32_0;
        frame.slot_22c = object_ptr->f32_4;
        frame.slot_228 = object_ptr->f32_8;
        frame.slot_60 = pair_2b4;
        FUN_003aa2b0(frame.slot_224, *((u32 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_001177d0_fval, frame.slot_2b4)->voidptr_0)), &frame.slot_230);
        FUN_003b7ef8(frame.slot_1a8, frame.slot_224);
        FUN_003b7ecc(&frame.slot_1b8, frame.slot_1a8, ((u8 *) (&frame.slot_2b4)) + 4);
        frame.slot_198 = frame.slot_1b8;
        frame.slot_194 = frame.slot_1b4;
        frame.slot_190 = (float) frame.slot_1b0;
        frame.slot_18c = value_f;
      }
      out_value = FUN_0036cf28(GenMulF(value->f32_1c, 0.5f));
      result = (u32) (((u64) out_value) >> 0x20);
      status_value = FUN_00361de0((s32) out_value, result);
      call_result = gt_fpu_bits(FUN_0036dec8((s32) status_value, (s32) (((u64) status_value) >> 0x20)));
      out_value = FUN_00361cb4((s32) out_value, result);
      frame.slot_d4 = gt_fpu_bits(FUN_0036dec8((s32) out_value, (s32) (((u64) out_value) >> 0x20)));
      frame.slot_d8 = 0;
      frame.slot_e0 = 0;
      frame.slot_dc = call_result;
      pair_2c4 = FUN_003a8248(&frame.slot_198, &frame.slot_e0);
      GT_STORE_P(frame.slot_2c4 , (LocalView_p2r9g_b04_00_001177d0_fval *) gt_ptr_from_u32((u32) pair_2c4));
      item_ptr = (LocalView_p2r9g_b04_00_001177d0_fval *) ((__INTPTR_TYPE__) (pair_2c4 >> 0x20));
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_001177d0_fval, frame.slot_2c4);
      rate_f = item_ptr->f32_8;
      time_f = object_ptr->f32_c;
      value_f = object_ptr->f32_0;
      scale_f = object_ptr->f32_4;
      ratio_f = object_ptr->f32_8;
      factor_f = item_ptr->f32_c;
      delta_f = item_ptr->f32_0;
      weight_f = item_ptr->f32_4;
      frame.slot_18c = GenSubF(GenSubF(GenSubF(GenMulF(time_f, factor_f), GenMulF(value_f, delta_f)), GenMulF(scale_f, weight_f)), GenMulF(ratio_f, rate_f));
      frame.slot_190 = GenAddF(GenAddF(GenSubF(GenMulF(value_f, weight_f), GenMulF(scale_f, delta_f)), GenMulF(ratio_f, factor_f)), GenMulF(time_f, rate_f));
      frame.slot_198 = GenAddF(GenAddF(GenSubF(GenMulF(scale_f, rate_f), GenMulF(ratio_f, weight_f)), GenMulF(value_f, factor_f)), GenMulF(time_f, delta_f));
      frame.slot_194 = GenAddF(GenAddF(GenSubF(GenMulF(ratio_f, delta_f), GenMulF(value_f, rate_f)), GenMulF(scale_f, factor_f)), GenMulF(time_f, weight_f));
      value->f32_d4 = frame.slot_198;
      value->f32_d8 = frame.slot_194;
      value->f32_dc = frame.slot_190;
      value->f32_e0 = frame.slot_18c;
      frame.slot_228 = GenNegF(value->f32_ec);
      frame.slot_22c = GenNegF(value->f32_e8);
      frame.slot_230 = GenNegF(value->f32_e4);
      frame.slot_60 = pair_2c4;
      frame.slot_2cc = FUN_003aa278(&frame.slot_198, &frame.slot_230);
      frame.slot_60 = frame.slot_2cc;
      FUN_003a8284(frame.slot_224, (s32) frame.slot_2cc, (s32) (((u64) frame.slot_2cc) >> 0x20));
      frame.slot_2d4 = FUN_003d8cb8(&frame.slot_23c, frame.slot_224);
      frame.slot_60 = frame.slot_2d4;
      FUN_003aa2fc(frame.slot_1a8, (s32) frame.slot_2d4, (s32) (((u64) frame.slot_2d4) >> 0x20));
      frame.slot_1b4 = frame.slot_9c;
      frame.slot_1b0 = frame.slot_98;
      frame.slot_1b8 = frame.slot_a0;
      value_f = (float) thunk_FUN_003b7e94(frame.slot_1a8, &frame.slot_1b8);
      value2->f32_3c = GenBitsF32((u32) 0x3f800000);
      value2->f32_30 = frame.slot_23c;
      value2->f32_38 = GenBitsF32((u32) frame.slot_234);
      frame.slot_238 = GenSubF(frame.slot_238, GenDivF(GenAddF(value_f, frame.slot_94), frame.slot_9c));
      value2->f32_34 = frame.slot_238;
    }
  }
  frame.slot_1f8 = 0;
  frame.slot_1f4 = 0;
  frame.slot_1f0 = 0;
  frame.slot_1ec = 0x3f800000;
  FUN_00346774(call_ptr, value2, &frame.slot_1f8);
  data_ptr = (void *) FUN_00112474();
  FUN_00112468(data_ptr, call_ptr);
  data_ptr = (void *) FUN_00112474();
  frame.slot_208 = value->f32_d4;
  frame.slot_204 = value->f32_d8;
  frame.slot_200 = value->f32_dc;
  frame.slot_1fc = value->f32_e0;
  FUN_fixa0436c_001123c4(data_ptr, &frame.slot_208);
  data_ptr = (void *) FUN_00112474();
  FUN_001121dc(value->f32_c, value->f32_10, data_ptr);
  value_f = *GT_LOAD_P(float, frame.slot_4c);
  scale_f = *GT_LOAD_P(float, frame.slot_50);
  value->f32_c4 = *call_ptr;
  value->f32_c8 = value_f;
  value->f32_cc = scale_f;
  value->f32_d0 = GenBitsF32((u32) 0x3f800000);
  if (value->u8_29 == '\0')
  {
    frame.slot_68 = value->f32_18;
    frame.slot_6c = value->f32_14;
    frame.slot_64 = 0x3f800000;
    frame.slot_a0 = 1.0f;
    frame.slot_90 = 0.0f;
    frame.slot_80 = 0.0f;
    frame.slot_70 = 0.0f;
    frame.slot_9c = 0.0f;
    frame.slot_8c = 0x3f800000;
    frame.slot_7c = 0.0f;
    frame.slot_98 = 0.0f;
    frame.slot_88 = 0.0f;
    frame.slot_78 = 0x3f800000;
    frame.slot_94 = 0.0f;
    frame.slot_84 = 0.0f;
    frame.slot_74 = 0.0f;
    FUN_0034a9d4(value2, &frame.slot_a0);
  }
  else
  {
    frame.slot_6c = 20.0f;
    frame.slot_64 = 0x3f800000;
    frame.slot_a0 = 1.0f;
    frame.slot_90 = 0.0f;
    frame.slot_80 = 0.0f;
    frame.slot_70 = 0.0f;
    frame.slot_9c = 0.0f;
    frame.slot_8c = 0x3f800000;
    frame.slot_7c = 0.0f;
    frame.slot_98 = 0.0f;
    frame.slot_88 = 0.0f;
    frame.slot_78 = 0x3f800000;
    frame.slot_68 = 0.0f;
    frame.slot_94 = 0.0f;
    frame.slot_84 = 0.0f;
    frame.slot_74 = 0.0f;
    FUN_0034a9d4(value2, &frame.slot_a0);
    FUN_650c_0034b2e4(-1.5707963705062866f, value2);
  }
  frame.slot_20c = 0x3f800000;
  frame.slot_218 = 0;
  frame.slot_214 = 0;
  frame.slot_210 = 0;
  FUN_00346774(call_ptr, value2, &frame.slot_218);
  return;
}
