/* GT PSP EBOOT 0x002ef870 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002ef870(Arg0Object_e3f4b8 *value, Arg1Object_29b8c2 *object2, void *value3, float *object4, u32 value5)
{
  Frame_002ef870 frame;
  u8 word;
  LocalView_p2r9g_b11_00_002ef870_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002ef870_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002ef870_fval *node_ptr;
  LocalView_p2r9g_b11_00_002ef870_fval2 *record_ptr;
  float *cursor;
  s32 offset;
  void *scan_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  GT_STORE_P(frame.slot_50 , (void *) object4);
  frame.slot_4c = value5;
  GT_LOAD_FN(Vcall_002ef870_1, GT_LOAD_P(Vtable_002ef870_object2, object2->ptr_0)->ptr_c)(frame.slot_190, object2, value3, object4, gt_ptr_from_u32(value5));
  thunk_FUN_0034cd70(frame.slot_190);
  GT_LOAD_FN(Vcall_002ef870_2, GT_LOAD_P(Vtable_002ef870_object2, object2->ptr_0)->ptr_8)(frame.slot_150, object2);
  value_f = (float) FUN_002f0b0c(frame.slot_150);
  frame.slot_1e8 = 0;
  frame.slot_1dc = frame.slot_160;
  frame.slot_1d8 = frame.slot_15c;
  frame.slot_1e4 = 0;
  frame.slot_1d4 = frame.slot_158;
  frame.slot_1d0 = frame.slot_180;
  frame.slot_1e0 = 0;
  frame.slot_1cc = frame.slot_17c;
  frame.slot_1c8 = frame.slot_178;
  if (value3 != 0)
  {
    scan_ptr = 0;
    frame.slot_1c4[1] = ((const float *) (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ef870_fval2, frame.slot_50))[1];
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ef870_fval2, frame.slot_50);
    while (1)
    {
      frame.slot_1c4[2] = record_ptr->f32_8;
      frame.slot_1c4[0] = record_ptr->f32_0;
      scan_ptr = scan_ptr + 1;
      FUN_fixf3244a_00346ce0((float *) (((u8 *) frame.slot_1c4) + 12), frame.slot_4c, frame.slot_1c4);
      FUN_00346a34(&frame.slot_1e8, &frame.slot_1e8, (float *) (((u8 *) frame.slot_1c4) + 12));
      if (value3 == scan_ptr)
        break;
      frame.slot_1c4[1] = record_ptr->f32_10;
      record_ptr = ((void *) record_ptr) + 0xc;
    }

  }
  scan_ptr = 0;
  FUN_00346610((float) ((__INTPTR_TYPE__) value3), &frame.slot_1e8);
  do
  {
    object_ptr = (LocalView_p2r9g_b11_00_002ef870_tmp *) ((__INTPTR_TYPE__) 1);
    do
    {
      word = object_ptr != 0;
      object_ptr = ((void *) object_ptr) + (-1);
    }
    while (word);
    object_ptr = (LocalView_p2r9g_b11_00_002ef870_tmp *) ((__INTPTR_TYPE__) 1);
    do
    {
      word = object_ptr != 0;
      object_ptr = ((void *) object_ptr) + (-1);
    }
    while (word);
    FUN_0034c9ec(gt_fpu_from_bits(frame.slot_1dc), gt_fpu_from_bits(frame.slot_1d8), gt_fpu_from_bits(frame.slot_1d4), gt_fpu_from_bits(frame.slot_1e8), gt_fpu_from_bits(frame.slot_1e4), gt_fpu_from_bits(frame.slot_1e0), gt_fpu_from_bits(frame.slot_1d0), gt_fpu_from_bits(frame.slot_1cc), &frame.slot_110, gt_fpu_from_bits(frame.slot_1c8));
    thunk_FUN_fix7c9175_0034a994(frame.slot_d0, &frame.slot_110, frame.slot_4c);
    frame.slot_90[1] = 3.4028235e+38f;
    frame.slot_90[3] = -3.4028235e+38f;
    frame.slot_90[0] = 3.4028235e+38f;
    frame.slot_90[2] = -3.4028235e+38f;
    if (value3 != 0)
    {
      object_ptr = 0;
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ef870_fval2, frame.slot_50);
      do
      {
        frame.slot_1a8 = record_ptr->f32_4;
        frame.slot_1a4 = record_ptr->f32_8;
        frame.slot_1c4[6] = record_ptr->f32_0;
        FUN_00346ce0(frame.slot_1a0, frame.slot_d0, (float *) (((u8 *) frame.slot_1c4) + 24));
        offset = 0;
        node_ptr = (void *) frame.slot_90;
        item_ptr = (void *) frame.slot_70;
        cursor = (void *) frame.slot_1a0;
        do
        {
          offset = offset + 1;
          scale_f = GenDivF(*cursor, GenNegF(frame.slot_1a0[2]));
          cursor = (float *) (((u8 *) cursor) + 4);
          if (scale_f < node_ptr->f32_0)
          {
            node_ptr->f32_0 = scale_f;
            *((float *) (((void *) item_ptr) + (-16))) = frame.slot_1a0[0];
            *((float *) (((void *) item_ptr) + (-12))) = frame.slot_1a0[1];
            *((float *) (((void *) item_ptr) + (-8))) = frame.slot_1a0[2];
          }
          if (node_ptr->f32_8 < scale_f)
          {
            node_ptr->f32_8 = scale_f;
            item_ptr->f32_8 = frame.slot_1a0[0];
            item_ptr->f32_c = frame.slot_1a0[1];
            item_ptr->f32_10 = frame.slot_1a0[2];
          }
          item_ptr = (LocalView_p2r9g_b11_00_002ef870_ptr *) (((u8 *) item_ptr) + 0xc);
          node_ptr = (LocalView_p2r9g_b11_00_002ef870_fval *) (((u8 *) node_ptr) + 4);
        }
        while (offset != 2);
        object_ptr = (LocalView_p2r9g_b11_00_002ef870_tmp *) (((u8 *) object_ptr) + 1);
        record_ptr = (LocalView_p2r9g_b11_00_002ef870_fval2 *) (((u8 *) record_ptr) + 12);
      }
      while (value3 != object_ptr);
    }
    record_ptr = (void *) frame.slot_90;
    node_ptr = (LocalView_p2r9g_b11_00_002ef870_fval *) (((u8 *) frame.slot_1c4) + 12);
    cursor = (void *) frame.slot_1c4;
    object_ptr = (void *) value;
    do
    {
      delta_f = record_ptr->f32_8;
      rate_f = record_ptr->f32_0;
      level_f = object_ptr->f32_4;
      time_f = object_ptr->f32_c;
      scale_f = GenMulF(level_f, rate_f);
      weight_f = GenSubF(scale_f, GenMulF(time_f, delta_f));
      ratio_f = GenAddF(GenSubF(GenSubF(level_f, time_f), GenMulF(delta_f, scale_f)), GenMulF(GenMulF(delta_f, time_f), rate_f));
      scale_f = GenSqrtF(GenAddF(GenMulF(ratio_f, ratio_f), GenMulF(GenMulF(GenSubF(GenMulF(level_f, delta_f), GenMulF(time_f, rate_f)), -4.0f), GenSubF(GenMulF(time_f, delta_f), scale_f))));
      if (weight_f == 0.0f)
      {
        node_ptr->f32_0 = GenDivF(GenAddF(rate_f, delta_f), GenSubF(GenMulF(rate_f, delta_f), 1.0f));
      }
      else
      {
        weight_f = GenDivF(0.5f, weight_f);
        factor_f = GenMulF(weight_f, GenAddF(ratio_f, scale_f));
        if ((1.0f <= GenMulF(rate_f, factor_f)) || (1.0f <= GenMulF(delta_f, factor_f)))
        {
          node_ptr->f32_0 = GenMulF(weight_f, GenSubF(ratio_f, scale_f));
        }
        else
        {
          node_ptr->f32_0 = factor_f;
        }
      }
      scale_f = node_ptr->f32_0;
      record_ptr = (LocalView_p2r9g_b11_00_002ef870_fval2 *) (((u8 *) record_ptr) + 4);
      object_ptr = (LocalView_p2r9g_b11_00_002ef870_tmp *) (((u8 *) object_ptr) + 4);
      node_ptr = (void *) (((u8 *) node_ptr) + 4);
      *cursor = GenDivF(GenSubF(GenDivF(GenAddF(delta_f, scale_f), GenSubF(1.0f, GenMulF(delta_f, scale_f))), GenDivF(GenAddF(rate_f, scale_f), GenSubF(1.0f, GenMulF(rate_f, scale_f)))), GenSubF(time_f, level_f));
      cursor = cursor + 1;
    }
    while (((void *) record_ptr) != ((float *) (((u8 *) frame.slot_90) + 8)));
    scale_f = GenMulF(value_f, frame.slot_1c4[1]);
    if (scale_f < frame.slot_1c4[0])
    {
      frame.slot_150[0] = GenDivF(1.0f, frame.slot_1c4[0]);
      frame.slot_13c = GenDivF(1.0f, GenDivF(frame.slot_1c4[0], value_f));
      frame.slot_1c4[4] = (float) FUN_002ef270(GenDivF(frame.slot_1c4[0], value_f), value->f32_8, value->f32_10, frame.slot_90[1], frame.slot_90[3]);
    }
    else
    {
      frame.slot_13c = GenDivF(1.0f, frame.slot_1c4[1]);
      frame.slot_150[0] = GenDivF(1.0f, scale_f);
      frame.slot_1c4[3] = (float) FUN_002ef270(scale_f, value->f32_4, value->f32_c, frame.slot_90[0], frame.slot_90[2]);
    }
    frame.slot_1f4 = frame.slot_1e8;
    frame.slot_1ec = frame.slot_1e0;
    scan_ptr = scan_ptr + 1;
    frame.slot_1f0 = frame.slot_1e4;
    FUN_00346a68(&frame.slot_1f4, &frame.slot_1f4, &frame.slot_1dc);
    scale_f = (float) FUN_00346720(&frame.slot_1f4);
    frame.slot_214 = frame.slot_100;
    frame.slot_218 = frame.slot_110;
    frame.slot_210 = frame.slot_f0;
    FUN_003465e8(GenSqrtF(scale_f), &frame.slot_218);
    frame.slot_20c = frame.slot_218;
    frame.slot_208 = frame.slot_214;
    frame.slot_204 = frame.slot_210;
    FUN_003465e8(frame.slot_1c4[3], &frame.slot_20c);
    frame.slot_22c = frame.slot_fc;
    frame.slot_230 = frame.slot_10c;
    frame.slot_228 = frame.slot_ec;
    FUN_003465e8(GenSqrtF(scale_f), &frame.slot_230);
    frame.slot_224 = frame.slot_230;
    frame.slot_220 = frame.slot_22c;
    frame.slot_21c = frame.slot_228;
    FUN_003465e8(frame.slot_1c4[4], &frame.slot_224);
    frame.slot_200 = frame.slot_20c;
    frame.slot_1fc = frame.slot_208;
    frame.slot_1f8 = frame.slot_204;
    FUN_b23f_00346a34(&frame.slot_200, &frame.slot_200, &frame.slot_224);
    FUN_00346a68(&frame.slot_1e8, &frame.slot_1e8, &frame.slot_200);
  }
  while (scan_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
  FUN_0034c9ec(gt_fpu_from_bits(frame.slot_1dc), gt_fpu_from_bits(frame.slot_1d8), gt_fpu_from_bits(frame.slot_1d4), gt_fpu_from_bits(frame.slot_1e8), gt_fpu_from_bits(frame.slot_1e4), gt_fpu_from_bits(frame.slot_1e0), gt_fpu_from_bits(frame.slot_1d0), gt_fpu_from_bits(frame.slot_1cc), ((Arg0Object_e3f4b8 *) ((void *) value + 0x60)), gt_fpu_from_bits(frame.slot_1c8));
  FUN_0034a734(((Arg0Object_e3f4b8 *) ((void *) value + 0x20)), frame.slot_150);
  return;
}
