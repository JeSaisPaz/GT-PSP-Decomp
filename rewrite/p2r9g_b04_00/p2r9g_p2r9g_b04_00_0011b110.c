/* GT PSP EBOOT 0x0011b110 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_0011b110(Arg0Object_e2474a *value, u32 value2, Arg2Object_1faeb0 *object3, s32 value4)
{
  Frame_0011b110 frame;
  LocalView_p2r9g_b04_00_0011b110_ptr *object_ptr;
  LocalView_p2r9g_b04_00_0011b110_ptr2 *item_ptr;
  LocalView_p2r9g_b04_00_0011b110_tmp *node_ptr;
  s32 state;
  float value_f;
  float scale_f;
  u32 word;
  u32 result;
  u32 call_result;
  float ratio_f;
  float factor_f;
  factor_f = object3->f32_0;
  value->f32_238 = GenAddF(value->f32_238, gt_fpu_cvt_s_w((s32) object3->u32_c));
  FUN_00324de4(GenBitsF32((u32) 0xc1200000), GenBitsF32((u32) 0x40000000), ((void *) value) + 0x1f8);
  FUN_00324de4(GenBitsF32((u32) 0x43340000), GenBitsF32((u32) 0x40000000), ((void *) value) + 0x204);
  FUN_00324de4(GenBitsF32((u32) 0x40800000), GenBitsF32((u32) 0x3f800000), ((void *) value) + 0x210);
  FUN_00324f50(factor_f, GenBitsF32((u32) 0x40400000), ((void *) value) + 0x1f8);
  FUN_00324f50(factor_f, GenBitsF32((u32) 0x40000000), ((void *) value) + 0x204);
  FUN_00324f50(factor_f, GenBitsF32((u32) 0x40000000), ((void *) value) + 0x210);
  node_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
  if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
  {
    if (value->s32_240 == 0)
    {
      value->u32_240 = 1;
      value->u8_c0 = 1;
      value_f = value->f32_238;
    }
    else
    {
      value_f = value->f32_238;
    }
    ratio_f = 0.0f;
    if (value_f < 240.0f)
    {
      node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) ((__INTPTR_TYPE__) 1);
      state = 1;
    }
    else
    {
      node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) ((__INTPTR_TYPE__) 1);
      state = 1;
      value->u32_23c = 2;
      value->u32_240 = 0;
    }
    goto label_1;
  }
  if (((s32) (((u32) ((__UINTPTR_TYPE__) node_ptr)))) < 2)
  {
    if (node_ptr == 0)
    {
      ratio_f = GenDivF(value->f32_238, 180.0f);
      if (180.0f <= value->f32_238)
      {
        value->u32_23c = 1;
        value->u32_240 = 0;
      }
    }
    else
    {
      ratio_f = 0.0f;
    }
  }
  else
  {
    if (node_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
    {
      if (value->s32_240 == 0)
      {
        value->u32_240 = 1;
        value->u8_c0 = 1;
        value_f = value->f32_238;
      }
      else
      {
        value_f = value->f32_238;
      }
      ratio_f = 0.0f;
      if (value_f < 300.0f)
      {
        node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) ((__INTPTR_TYPE__) 2);
        state = 2;
      }
      else
      {
        node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) ((__INTPTR_TYPE__) 2);
        state = 2;
        value->u32_23c = 3;
        value->u32_240 = 0;
      }
      goto label_1;
    }
    ratio_f = 0.0f;
    if (node_ptr == ((void *) ((__INTPTR_TYPE__) 3)))
    {
      if (value->s32_240 == 0)
      {
        value->u32_240 = 1;
        value->u8_c0 = 1;
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0011b110_tmp, value->ptr_1e0);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0011b110_tmp, value->ptr_1e0);
      }
      if (((u8) node_ptr->s8_1fbc) == '\0')
      {
        if (node_ptr->s8_1fbd == '\0')
        {
          FUN_001241e4(node_ptr, 0);
          ratio_f = 0.0f;
          node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) ((__INTPTR_TYPE__) 1);
          state = 0;
          value->s32_23c = value->s32_23c + 1;
          value->u32_240 = 0;
          goto label_1;
        }
        value_f = value->f32_238;
      }
      else
      {
        value_f = value->f32_238;
      }
      if (value_f < 420.0f)
      {
        ratio_f = 0.0f;
        node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) ((__INTPTR_TYPE__) 3);
        state = 3;
      }
      else
      {
        FUN_001241e4(node_ptr, 3);
        ratio_f = 0.0f;
        node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) ((__INTPTR_TYPE__) 3);
        state = 3;
        value->s32_23c = value->s32_23c + 1;
        value->u32_240 = 0;
      }
      goto label_1;
    }
  }
  node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) ((__INTPTR_TYPE__) 1);
  state = 0;
  if (1.0f < ratio_f)
  {
    ratio_f = 1.0f;
  }
  label_1:
  FUN_001187c4(ratio_f, &frame.slot_120, value, gen_arru8_004ee7b4 + (state * 0x1c), gen_arru8_004ee7b4 + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x1c));

  node_ptr = (LocalView_p2r9g_b04_00_0011b110_tmp *) (((u8 *) value) + 0x10);
  value->f32_21c = GenBitsF32((u32) frame.slot_120);
  value->f32_220 = GenBitsF32((u32) frame.slot_11c);
  value->f32_224 = GenBitsF32((u32) frame.slot_118);
  value->f32_228 = GenBitsF32((u32) frame.slot_114);
  value->f32_230 = GenBitsF32((u32) frame.slot_10c);
  value->f32_22c = GenBitsF32((u32) frame.slot_110);
  value->f32_234 = GenBitsF32((u32) frame.slot_108);
  FUN_1eba_0034a648(node_ptr);
  FUN_1eba_0034a648(frame.slot_100);
  FUN_1eba_0034a648(frame.slot_c0);
  if (((value4 < 0) || ((state = FUN_000d890c(value2, value4), state != 1))) || ((object_ptr = (void *) FUN_9ec7_000d8d90(value2, value4), object_ptr == 0)))
  {
    value->f32_1e4 = GenBitsF32((u32) 0);
    value->f32_1f0 = GenBitsF32((u32) 0);
    value->f32_1e8 = GenBitsF32((u32) 0);
    value->f32_1ec = GenBitsF32((u32) 0);
  }
  else
  {
    ratio_f = 0.017453292f;
    item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0011b110_1, GT_LOAD_P(Vtable_0011b110_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr));
    factor_f = GenBitsF32((u32) item_ptr->u32_0);
    word = item_ptr->u32_4;
    scale_f = item_ptr->f32_8;
    item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0011b110_1, GT_LOAD_P(Vtable_0011b110_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr));
    result = item_ptr->u32_0;
    call_result = item_ptr->u32_4;
    value_f = (float) item_ptr->f32_8;
    frame.slot_80 = 0x3f800000;
    frame.slot_70 = 0;
    frame.slot_60 = 0;
    frame.slot_7c = 0;
    frame.slot_6c = 0x3f800000;
    frame.slot_5c = 0;
    frame.slot_78 = 0;
    frame.slot_68 = 0;
    frame.slot_58 = 0x3f800000;
    frame.slot_74 = 0;
    frame.slot_64 = 0;
    frame.slot_54 = 0;
    frame.slot_44 = 0x3f800000;
    frame.slot_50 = factor_f;
    frame.slot_4c = GenBitsF32((u32) word);
    frame.slot_48 = scale_f;
    FUN_0034a9d4(frame.slot_100, &frame.slot_80);
    FUN_650c_0034b3b0(gt_fpu_from_bits(call_result), frame.slot_100);
    FUN_650c_0034b2e4(gt_fpu_from_bits(result), frame.slot_100);
    FUN_650c_0034b47c(GenNegF(value_f), frame.slot_100);
    FUN_c667_0034b3b0(GenMulF(value->f32_22c, ratio_f), frame.slot_c0);
    FUN_c667_0034b2e4(GenMulF(value->f32_228, ratio_f), frame.slot_c0);
    frame.slot_50 = value->f32_21c;
    frame.slot_4c = value->f32_220;
    frame.slot_48 = value->f32_224;
    frame.slot_44 = 0x3f800000;
    frame.slot_80 = 0x3f800000;
    frame.slot_70 = 0;
    frame.slot_60 = 0;
    frame.slot_7c = 0;
    frame.slot_6c = 0x3f800000;
    frame.slot_5c = 0;
    frame.slot_78 = 0;
    frame.slot_68 = 0;
    frame.slot_58 = 0x3f800000;
    frame.slot_74 = 0;
    frame.slot_64 = 0;
    frame.slot_54 = 0;
    FUN_0034a9d4(frame.slot_c0, &frame.slot_80);
    FUN_0034a9d4(node_ptr, frame.slot_100);
    FUN_0034a9d4(node_ptr, frame.slot_c0);
    value->f32_1e4 = value->f32_40;
    value->f32_1e8 = value->f32_44;
    value->f32_1ec = value->f32_48;
    value->f32_1f0 = value->f32_4c;
    value->f32_50 = value->f32_1e4;
    value->f32_54 = value->f32_1e8;
    value->f32_58 = value->f32_1ec;
    value->f32_5c = value->f32_1f0;
    value->f32_60 = GenMulF(value->f32_228, ratio_f);
    value->f32_64 = GenMulF(value->f32_22c, ratio_f);
    value->u32_6c = 0;
    value->u32_68 = 0;
  }
  return;
}
