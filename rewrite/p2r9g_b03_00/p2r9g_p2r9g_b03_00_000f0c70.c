/* GT PSP EBOOT 0x000f0c70 - leaf helper */
#include "p2r9g_b03_00.h"
#include "../include/gt_fpu.h"
void p2r9g_p2r9g_b03_00_000f0c70(Arg0Object_18c101 *value, u32 value2, u32 value3, void *value4)
{
  Frame_000f0c70 frame;
  LocalView_p2r9g_b03_00_000f0c70_tmp *object_ptr;
  LocalView_p2r9g_b03_00_000f0c70_ptr *item_ptr;
  s8 offset;
  u8 word;
  LocalView_p2r9g_b03_00_000f0c70_tmp2 *node_ptr;
  LocalView_p2r9g_b03_00_000f0c70_fval *record_ptr;
  s32 delta;
  s32 state;
  u16 data_word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  s16 distance;
  s16 stride;
  s16 amount;
  float delta_f;
  if (value->s32_10 != 3)
  {
    frame.slot_5c = value3;
    value_f = (float) FUN_00151334(value2);
    FUN_001511e0(value2, &frame.slot_a4);
    frame.slot_f8 = frame.slot_a4;
    frame.slot_f0 = frame.slot_9c;
    frame.slot_f4 = frame.slot_a0;
    scale_f = FUN_00152184(0, value2);
    ratio_f = FUN_00152098(0, value2);
    frame.slot_e4 = FUN_0015201c(0, value2);
    frame.slot_ec = scale_f;
    frame.slot_e8 = ratio_f;
    scale_f = FUN_00151fb0(0, value2);
    ratio_f = FUN_00151f44(0, value2);
    frame.slot_d8 = FUN_00151ed8(0, value2);
    frame.slot_e0 = scale_f;
    frame.slot_dc = ratio_f;
    scale_f = FUN_00152200(0, value2);
    ratio_f = FUN_001522d0(0, value2);
    factor_f = (float) FUN_00152268(0, value2);
    FUN_00348bdc(scale_f, ratio_f, GenNegF(factor_f), frame.slot_94);
    frame.slot_d0 = 0x3f800000;
    frame.slot_d4 = 0;
    frame.slot_cc = 0;
    FUN_00347aa8(frame.slot_94, &frame.slot_d4);
    object_ptr = (void *) FUN_000a66d8(value4);
    state = gt_fpu_bits(object_ptr->f32_30);
    if (0 < state)
    {
      GT_STORE_P(frame.slot_60 , (void *) (((void *) value) + 0xc));
      delta = 0;
      factor_f = GenAbsF(GenMulF(value_f, 3.6f));
      node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
      while (1)
      {
        record_ptr = ((void *) node_ptr) + (delta * 0x10);
        if ((s32) gt_fpu_bits(record_ptr->f32_c) < 3)
        {
          frame.slot_a8 = record_ptr->f32_8;
          frame.slot_b0 = record_ptr->f32_0;
          frame.slot_ac = record_ptr->f32_4;
          FUN_6c6e_00347aa8(frame.slot_94, &frame.slot_b0);
          FUN_00346a34(&frame.slot_b0, &frame.slot_b0, &frame.slot_ec);
          frame.slot_bc = frame.slot_b0;
          frame.slot_b8 = frame.slot_ac;
          frame.slot_b4 = frame.slot_a8;
          FUN_00346a68(&frame.slot_bc, &frame.slot_bc, &frame.slot_e0);
          delta_f = (float) FUN_003469a0(&frame.slot_d4, &frame.slot_bc);
          if (delta_f < 0.0f)
          {
            node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b03_00_000f0c70_tmp, value->ptr_8)->voidptr_404);
            if (((u32) ((__UINTPTR_TYPE__) (((void *) node_ptr) + 0x13))) < 0x101)
            {
              node_ptr = (LocalView_p2r9g_b03_00_000f0c70_tmp2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f0c70_tmp, value->ptr_8)) + ((((s32) ((__INTPTR_TYPE__) node_ptr)) * 4) * 4));
              node_ptr->u32_4 = 0x13;
              if (node_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
              {
                frame.slot_c4 = 1.0f;
                frame.slot_c8 = 0.0f;
                frame.slot_c0 = 0.0f;
                FUN_0034be74(&frame.slot_84, &frame.slot_b0, &frame.slot_c8);
                FUN_6c6e_00347aa8(&frame.slot_84, &frame.slot_b0);
                weight_f = (float) FUN_003b5130(-0.05000000074505806f, 0.05000000074505806f, GT_LOAD_P(void, frame.slot_60));
                delta_f = frame.slot_a8;
                frame.slot_b0 = GenAddF(frame.slot_b0, weight_f);
                frame.slot_a8 = (float) FUN_003b5130(-0.05000000074505806f, 0.05000000074505806f, GT_LOAD_P(void, frame.slot_60));
                frame.slot_a8 = GenAddF(delta_f, frame.slot_a8);
                FUN_0034b71c(&frame.slot_84);
                FUN_6c6e_00347aa8(&frame.slot_84, &frame.slot_b0);
                node_ptr->f32_8 = frame.slot_b0;
                node_ptr->f32_c = frame.slot_ac;
                node_ptr->f32_10 = frame.slot_a8;
                node_ptr->u32_14 = frame.slot_d4;
                node_ptr->u32_18 = frame.slot_d0;
                node_ptr->u32_1c = frame.slot_cc;
                delta_f = (float) FUN_3e18_003469a0(&frame.slot_d4, &frame.slot_e0);
                node_ptr->f32_20 = GenNegF(delta_f);
                node_ptr->u32_24 = frame.slot_f8;
                node_ptr->u32_2c = frame.slot_f0;
                node_ptr->u32_28 = frame.slot_f4;
                node_ptr->u32_30 = 0;
                node_ptr->u32_38 = 0;
                node_ptr->u32_34 = 0;
                node_ptr->u32_3c = 0;
                node_ptr->u32_44 = 0;
                node_ptr->u32_40 = 0;
                node_ptr->u8_4a = 0x80;
                node_ptr->u8_49 = 0x1e;
                delta_f = FUN_0031aff8(FUN_0031ad60(GT_LOAD_P(void, frame.slot_60)));
                delta_f = GenMulF(delta_f, 1000.0f);
                distance = (s16) gt_fpu_trunc_w(delta_f);
                if (2.1474836e+09f <= delta_f)
                {
                  distance = (s16) gt_fpu_trunc_w(GenSubF(delta_f, 2.1474836e+09f));
                }
                data_word = (u16) gt_fpu_trunc_w(factor_f);
                node_ptr->s16_4c = distance + 0x708;
                node_ptr->u8_48 = 1;
                if (2.1474836e+09f <= factor_f)
                {
                  data_word = (u16) gt_fpu_trunc_w(GenSubF(factor_f, 2.1474836e+09f));
                }
                node_ptr->u16_4e = data_word;
                node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f0c70_tmp, value->ptr_8);
                node_ptr->u32_404 = node_ptr->s32_404 + ((u32) (*((u16 *) (((u8 *) (((void *) node_ptr) + (node_ptr->s32_404 * 4))) + 4))));
              }
            }
          }
        }
        delta = delta + 1;
        if (state == delta)
          break;
        node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
      }

    }
    item_ptr = (void *) FUN_000a0264(frame.slot_5c);
    if (item_ptr != 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b03_00_000f0c70_tmp, value->ptr_8)->voidptr_404);
      if (((u32) ((__UINTPTR_TYPE__) (((void *) object_ptr) + 0x13))) < 0x101)
      {
        object_ptr = (LocalView_p2r9g_b03_00_000f0c70_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f0c70_tmp, value->ptr_8)) + ((((s32) ((__INTPTR_TYPE__) object_ptr)) * 4) * 4));
        object_ptr->u32_4 = 0x13;
        if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
        {
          object_ptr->u32_14 = frame.slot_d4;
          delta_f = 0.0f;
          object_ptr->u32_18 = frame.slot_d0;
          object_ptr->u32_1c = frame.slot_cc;
          factor_f = (float) FUN_3e18_003469a0(&frame.slot_d4, &frame.slot_e0);
          object_ptr->f32_20 = GenNegF(factor_f);
          record_ptr = (void *) FUN_000a029c(frame.slot_5c);
          frame.slot_bc = record_ptr->f32_0;
          frame.slot_b8 = record_ptr->f32_4;
          frame.slot_b4 = record_ptr->f32_8;
          factor_f = (float) FUN_465b_003469a0(&frame.slot_bc, &frame.slot_f8);
          frame.slot_110 = frame.slot_bc;
          frame.slot_10c = frame.slot_b8;
          frame.slot_108 = frame.slot_b4;
          FUN_003465e8(GenAddF(factor_f, factor_f), &frame.slot_110);
          frame.slot_104 = frame.slot_110;
          frame.slot_100 = frame.slot_10c;
          frame.slot_fc = frame.slot_108;
          FUN_00346a68(&frame.slot_104, &frame.slot_104, &frame.slot_f8);
          frame.slot_c4 = GenNegF(frame.slot_100);
          frame.slot_c0 = GenNegF(frame.slot_fc);
          frame.slot_c8 = GenNegF(frame.slot_104);
          frame.slot_ac = 1.0f;
          frame.slot_b0 = delta_f;
          frame.slot_a8 = delta_f;
          FUN_0034be74(frame.slot_74, &frame.slot_bc, &frame.slot_b0);
          FUN_6c6e_00347aa8(frame.slot_74, &frame.slot_c8);
          if (frame.slot_c4 < delta_f)
          {
            frame.slot_c4 = GenNegF(frame.slot_c4);
          }
          frame.slot_c4 = GenMulF(frame.slot_c4, 0.5f);
          factor_f = GenSqrtF(GenAddF(GenMulF(frame.slot_c8, frame.slot_c8), GenMulF(frame.slot_c0, frame.slot_c0)));
          if (factor_f < frame.slot_c4)
          {
            frame.slot_c4 = factor_f;
          }
          factor_f = (float) FUN_00346720(&frame.slot_c8);
          FUN_003465e8(GenDivF(1.0f, GenSqrtF(factor_f)), &frame.slot_c8);
          frame.slot_c4 = GenAddF(frame.slot_c4, 0.2588f);
          factor_f = (float) FUN_00346720(&frame.slot_c8);
          FUN_003465e8(GenDivF(1.0f, GenSqrtF(factor_f)), &frame.slot_c8);
          FUN_888e_0034b71c(frame.slot_74);
          FUN_6c6e_00347aa8(frame.slot_74, &frame.slot_c8);
          factor_f = (float) FUN_3e18_003469a0(&frame.slot_f8, &frame.slot_f8);
          FUN_003465e8(GenMulF(GenSqrtF(factor_f), 0.5f), &frame.slot_c8);
          factor_f = frame.slot_c4;
          weight_f = FUN_0031aff8(FUN_888e_0031ad60(((void *) value) + 0xc));
          frame.slot_c4 = GenAddF(factor_f, GenMulF(weight_f, 5.0f));
          object_ptr->f32_24 = frame.slot_c8;
          object_ptr->f32_28 = frame.slot_c4;
          object_ptr->f32_2c = frame.slot_c0;
          frame.slot_7c = 0.05f;
          frame.slot_84 = delta_f;
          frame.slot_80 = delta_f;
          FUN_6c6e_00347aa8(frame.slot_74, &frame.slot_84);
          object_ptr->f32_30 = frame.slot_84;
          object_ptr->f32_34 = frame.slot_80;
          object_ptr->f32_38 = frame.slot_7c;
          frame.slot_84 = 0.1f;
          frame.slot_80 = delta_f;
          frame.slot_7c = delta_f;
          FUN_6c6e_00347aa8(frame.slot_74, &frame.slot_84);
          object_ptr->f32_3c = frame.slot_84;
          object_ptr->f32_40 = frame.slot_80;
          object_ptr->f32_44 = frame.slot_7c;
          object_ptr->u32_8 = item_ptr->u32_0;
          object_ptr->u32_c = item_ptr->u32_4;
          object_ptr->u32_10 = item_ptr->u32_8;
          factor_f = (float) FUN_000a02a8(frame.slot_5c);
          state = gt_fpu_trunc_w(GenDivF(GenSubF(factor_f, 1e+07f), 1e+07f));
          word = 1;
          if (0 < state)
          {
            word = 0x18;
            if (state < 0x19)
            {
              word = (s8) state;
            }
          }
          object_ptr->u8_48 = word;
          distance = 0x640;
          state = gt_fpu_trunc_w(GenDivF(factor_f, 1e+07f));
          offset = '(';
          if (state < 0x29)
          {
            distance = ((s16) state) * ((s16) state);
            offset = (s8) state;
          }
          object_ptr->s8_49 = offset + '\x1e';
          object_ptr->u8_4a = 0x80;
          factor_f = FUN_0031aff8(FUN_888e_0031ad60((Arg0Object_18c101 *) (((u8 *) value) + 0xc)));
          factor_f = GenMulF(factor_f, 1000.0f);
          stride = (s16) gt_fpu_trunc_w(factor_f);
          if (2.1474836e+09f <= factor_f)
          {
            stride = (s16) gt_fpu_trunc_w(GenSubF(factor_f, 2.1474836e+09f));
          }
          value_f = GenAbsF(GenMulF(value_f, 3.6f));
          amount = (s16) gt_fpu_trunc_w(value_f);
          object_ptr->s16_4c = stride + 2000;
          if (2.1474836e+09f <= value_f)
          {
            amount = (s16) gt_fpu_trunc_w(GenSubF(value_f, 2.1474836e+09f));
          }
          object_ptr->s16_4e = amount + distance;
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f0c70_tmp, value->ptr_8);
          object_ptr->u32_404 = object_ptr->s32_404 + ((u32) (*((u16 *) ((((u8 *) object_ptr) + (object_ptr->s32_404 * 4)) + 4))));
        }
      }
    }
  }
  return;
}
