/* GT PSP EBOOT 0x001153b8 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_001153b8(Arg0Object_49c61c *value, Arg1Object_59c748 *value2, u32 value3, s32 value4)
{
  Frame_001153b8 frame;
  u8 word;
  u8 *aux_ptr;
  LocalView_p2r9g_b04_00_001153b8_ptr2 *object_ptr;
  LocalView_p2r9g_b04_00_001153b8_ptr3 *item_ptr;
  void *temp_ptr;
  float value_f;
  u32 data_word;
  LocalView_p2r9g_b04_00_001153b8_ptr4 *node_ptr;
  void *call_ptr;
  float *data_ptr;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  float offset_f;
  float limit_f;
  float range_f;
  float amount_f;
  u8 *value_bytes = (u8 *) value;
  (void) value3;
  object_ptr = (void *) FUN_000d8d90(value2, value4);
  call_ptr = (void *) GT_LOAD_P(void, value->voidptr_400);
  frame.slot_fc = GenBitsF32((u32) 0);
  frame.slot_f8 = GenBitsF32((u32) 0);
  frame.slot_f4 = GenBitsF32((u32) 0);
  frame.slot_f0 = 0;
  frame.slot_dc = 0.0f;
  frame.slot_d8 = 0.0f;
  frame.slot_d4 = 0;
  frame.slot_d0 = 0;
  frame.slot_cc = 0.0f;
  frame.slot_c8 = 0.0f;
  frame.slot_c4 = 0;
  frame.slot_c0 = 0;
  if (call_ptr == 0)
  {
    label_1:
    if (object_ptr == 0)
    {
      return;
    }

    if (value->s32_1f8 == 0)
    {
      return;
    }
    item_ptr = (void *) FUN_001150bc(value, value2, value4, &frame.slot_160);
  }
  else
  {
    if (GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001153b8_2, value->ptr_1fc) == 0)
    {
      item_ptr = 0;
      temp_ptr = call_ptr;
      call_ptr = 0;
      if (value4 < 0)
      {
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001153b8_1, value->ptr_204)->ptr_8 , (void *) value2);
        value->f32_208 = GenAddF(value->f32_208, 0.2f);
        value_f = FUN_4636_000cebc8(value->f32_208, gt_ptr_from_u32(value2->u32_61c));
        value->f32_80 = GenBitsF32((u32) 0x42180000);
        value->f32_208 = value_f;
        FUN_001166a0(value_f, gt_fpu_from_bits(0), GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001153b8_1, value->ptr_204));
        FUN_0012232c(GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001153b8_1, value->ptr_204), ((void *) value) + 0x10);
        return;
      }
    }
    else
    {
      frame.slot_160 = GenAddF(value->f32_40c, GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001153b8_2, value->ptr_1fc)->f32_14);
      item_ptr = (void *) FUN_00114c84(frame.slot_160, value, gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x1fc))));
      scale_f = GenAddF(value->f32_40c, 0.5f);
      value->f32_40c = scale_f;
      temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_400);
      if (GenSubF(GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001153b8_2, value->ptr_1fc)->f32_18, GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_001153b8_2, value->ptr_1fc)->f32_14) < scale_f)
      {
        value->f32_40c = GenBitsF32((u32) 0);
      }
    }
    if ((temp_ptr == 0) || (call_ptr == 0))
      goto label_1;
  }
  if (item_ptr == 0)
  {
    value->u8_cc = 0;
    return;
  }
  frame.slot_5c = 0;
  word = item_ptr != GT_LOAD_P(LocalView_p2r9g_b04_00_001153b8_ptr3, value->ptr_200);
  frame.slot_60 = 0;
  if (word)
  {
    GT_STORE_P(value->ptr_200 , (void *) item_ptr);
    FUN_00114bb8(value);
    value->u8_c0 = 1;
    value_f = FUN_5f0c_0031aff8((s32) FUN_4218_0031ad60(gen_arrs32_004ee8a8));
    value->f32_3f8 = value_f;
  }
  frame.slot_5c = (u32) word;
  frame.slot_60 = (u32) word;
  if (value->u8_3fc == '\x01')
  {
    value->u8_3fc = 0;
    frame.slot_5c = 1;
    data_word = item_ptr->u32_0;
  }
  else
  {
    data_word = item_ptr->u32_0;
  }
  if ((data_word & 0x30) == 0)
  {
    scale_f = GenDivF(GenSubF(frame.slot_160, (float) item_ptr->f32_4), GenSubF((float) item_ptr->f32_8, (float) item_ptr->f32_4));
  }
  else
  {
    scale_f = 0.0f;
    if ((data_word & 0x30) == 0x10)
    {
      scale_f = GenMulF(GenDivF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_1f4)), (float) item_ptr->f32_8), 60.0f);
    }
  }
  value->u8_408 = 0;
  if (scale_f < 0.0f)
  {
    value->u8_408 = 1;
  }
  if (1.0f < scale_f)
  {
    value->u8_408 = 1;
  }
  if (scale_f < 0.0f)
  {
    scale_f = 0.0f;
  }
  else
    if (1.0f < scale_f)
  {
    scale_f = 1.0f;
  }
  if ((frame.slot_60 != 0) && (0.5f < scale_f))
  {
    frame.slot_60 = 0;
  }
  value_f = FUN_00103a44(scale_f, item_ptr->u32_34, gen_u8_004ee12c);
  ratio_f = FUN_00103a44(scale_f, item_ptr->u32_38, gen_u8_004ee12c);
  frame.slot_f4 = FUN_00103a44(scale_f, item_ptr->u32_3c, gen_u8_004ee12c);
  frame.slot_f0 = 0;
  frame.slot_fc = value_f;
  frame.slot_f8 = ratio_f;
  FUN_00114cdc(scale_f, &frame.slot_10c, value, ((void *) item_ptr) + 0x64, 2);
  frame.slot_dc = frame.slot_10c;
  frame.slot_d8 = frame.slot_108;
  frame.slot_d4 = frame.slot_104;
  frame.slot_d0 = frame.slot_100;
  FUN_2125_fix82cbd5_00114cdc(scale_f, &frame.slot_11c, value, ((void *) item_ptr) + 0x50, 2);
  frame.slot_cc = (float) frame.slot_11c;
  frame.slot_c8 = (float) frame.slot_118;
  frame.slot_c4 = frame.slot_114;
  frame.slot_c0 = frame.slot_110;
  if (frame.slot_dc < 0.0f)
  {
    frame.slot_dc = 0.0f;
  }
  if (frame.slot_d8 < 0.0f)
  {
    frame.slot_d8 = 0.0f;
  }
  factor_f = (float) FUN_00103a44(scale_f, item_ptr->u32_4c, gen_u8_004ee12c);
  level_f = (float) item_ptr->f32_5c;
  rate_f = (float) item_ptr->f32_60;
  if (frame.slot_5c != 0)
  {
    FUN_00122384(frame.slot_dc, ((void *) value) + 0x31c);
    FUN_00122384(frame.slot_d8, ((void *) value) + 0x348);
    FUN_00122384(frame.slot_cc, ((void *) value) + 0x374);
    FUN_00122384(frame.slot_c8, (Arg0Object_49c61c *) (value_bytes + 0x3a0));
  }
  frame.slot_dc = (float) FUN_0012290c(frame.slot_dc, (Arg0Object_49c61c *) (value_bytes + 0x31c));
  frame.slot_d8 = (float) FUN_0012290c(frame.slot_d8, (Arg0Object_49c61c *) (value_bytes + 0x348));
  frame.slot_cc = (float) FUN_0012290c(frame.slot_cc, (Arg0Object_49c61c *) (value_bytes + 0x374));
  frame.slot_c8 = (float) FUN_0012290c(frame.slot_c8, (Arg0Object_49c61c *) (value_bytes + 0x3a0));
  value->f32_50 = frame.slot_fc;
  value->f32_54 = frame.slot_f8;
  value->f32_58 = frame.slot_f4;
  value->f32_5c = GenBitsF32((u32) frame.slot_f0);
  if ((((item_ptr->u32_0 & 0x200) == 0) || (frame.slot_60 == 0)) && ((item_ptr->u32_0 & 0xc) != 0))
  {
    node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001153b8_1, GT_LOAD_P(Vtable_001153b8_ptr2, object_ptr->ptr_0)->ptr_38)(object_ptr));
    frame.slot_b4 = GenBitsF32((u32) node_ptr->u32_8);
    frame.slot_b0 = node_ptr->u32_c;
    frame.slot_bc = GenBitsF32((u32) node_ptr->u32_0);
    frame.slot_b8 = GenAddF((float) node_ptr->f32_4, gen_fdata_004d9bb4);
  }
  else
  {
    value_f = FUN_00103a44(scale_f, item_ptr->u32_40, gen_u8_004ee12c);
    weight_f = (float) FUN_00103a44(scale_f, item_ptr->u32_44, gen_u8_004ee12c);
    frame.slot_b4 = FUN_00103a44(scale_f, item_ptr->u32_48, gen_u8_004ee12c);
    frame.slot_b0 = 0;
    frame.slot_bc = value_f;
    frame.slot_b8 = weight_f;
  }
  call_ptr = (Arg0Object_49c61c *) (value_bytes + 0x10);
  if ((item_ptr->u32_0 & 0x400) != 0)
  {
    value->f32_3f8 = GenBitsF32((u32) 0x3f800000);
  }
  FUN_00114d88(value, call_ptr, item_ptr);
  GT_STORE_P(frame.slot_54 , (float *) (value_bytes + 100));
  frame.slot_15c = frame.slot_fc;
  GT_STORE_P(frame.slot_58 , (float *) (value_bytes + 0x68));
  frame.slot_158 = frame.slot_f8;
  time_f = 3.1415927f;
  data_ptr = (void *) (value_bytes + 0x60);
  frame.slot_154 = frame.slot_f4;
  frame.slot_150 = frame.slot_f0;
  FUN_003468d4(&frame.slot_15c, &frame.slot_15c, &frame.slot_bc);
  weight_f = (float) FUN_00346744(&frame.slot_15c);
  frame.slot_12c = frame.slot_bc;
  frame.slot_128 = frame.slot_b8;
  frame.slot_124 = frame.slot_b4;
  frame.slot_120 = frame.slot_b0;
  value->f32_a8 = GenSqrtF(weight_f);
  FUN_003468d4(&frame.slot_12c, &frame.slot_12c, &frame.slot_fc);
  frame.slot_ec = frame.slot_12c;
  frame.slot_e8 = frame.slot_128;
  frame.slot_e4 = frame.slot_124;
  frame.slot_e0 = frame.slot_120;
  weight_f = (float) FUN_00346744(&frame.slot_ec);
  weight_f = GenSqrtF(weight_f);
  delta_f = (float) FUN_00346744(&frame.slot_ec);
  FUN_003466a0(GenDivF(1.0f, GenSqrtF(delta_f)), &frame.slot_ec);
  value_f = fn_str_hbinaryreader_00362e88(frame.slot_e8);
  value->f32_60 = value_f;
  range_f = (float) FUN_00362fbc(frame.slot_ec, frame.slot_e4);
  value->f32_64 = GenSubF(range_f, time_f);
  amount_f = value->f32_3f8;
  FUN_00114cdc(scale_f, frame.slot_13c, value, (LocalView_p2r9g_b04_00_001153b8_ptr3 *) (((u8 *) item_ptr) + 108), 1);
  scale_f = value->f32_64;
  value->f32_68 = GenMulF(GenMulF(amount_f, frame.slot_13c[0]), 0.017453292f);
  if (time_f < scale_f)
  {
    value->f32_64 = GenSubF(scale_f, 6.2831855f);
  }
  else
  {
    if ((-3.1415927f) <= scale_f)
    {
      data_word = item_ptr->u32_0;
      goto label_2;
    }
    value->f32_64 = GenAddF(scale_f, 6.2831855f);
  }
  data_word = item_ptr->u32_0;
  label_2:
  if ((data_word & 0x100) == 0)
  {
    value->f32_80 = factor_f;
  }
  else
  {
    scale_f = (float) fn_str_hbinaryreader_00361f0c(GenDivF(1.0f, GenDivF(GenAddF(weight_f, weight_f), factor_f)));
    scale_f = GenMulF(GenAddF(scale_f, scale_f), 57.29578f);
    value->f32_80 = scale_f;
    if (scale_f < level_f)
    {
      value->f32_80 = level_f;
    }
    scale_f = value->f32_80;
    if (rate_f < scale_f)
    {
      value->f32_80 = rate_f;
      scale_f = rate_f;
    }
    value_f = FUN_00122140(scale_f);
    value->f32_80 = value_f;
  }

  if ((item_ptr->u32_0 & 0xc) == 0)
  {
    data_word = item_ptr->u32_0;
  }
  else
  {
    if (frame.slot_5c != 0)
    {
      FUN_00122384(*data_ptr, (Arg0Object_49c61c *) (value_bytes + 0x20c));
      FUN_650c_00122384(*GT_LOAD_P(float, frame.slot_54), (Arg0Object_49c61c *) (value_bytes + 0x268));
      FUN_650c_00122384(*GT_LOAD_P(float, frame.slot_58), ((Arg0Object_49c61c *) ((void *) value + 0x2c4)));
      FUN_00122384(value->f32_80, ((Arg0Object_49c61c *) ((void *) value + 0x2f0)));
    }
    scale_f = (float) FUN_00122ea0(*data_ptr, frame.slot_dc, ((Arg0Object_49c61c *) ((void *) value + 0x20c)));
    *data_ptr = scale_f;
    scale_f = (float) FUN_9c0d_00122ea0(*GT_LOAD_P(float, frame.slot_54), frame.slot_d8, ((Arg0Object_49c61c *) ((void *) value + 0x268)));
    *GT_LOAD_P(float, frame.slot_54) = scale_f;
    scale_f = (float) FUN_0012290c(*GT_LOAD_P(float, frame.slot_58), ((Arg0Object_49c61c *) ((void *) value + 0x2c4)));
    *GT_LOAD_P(float, frame.slot_58) = scale_f;
    value_f = FUN_0012290c(value->f32_80, ((Arg0Object_49c61c *) ((void *) value + 0x2f0)));
    value->f32_80 = value_f;
    data_word = item_ptr->u32_0;
  }
  scale_f = value->f32_80;
  if ((data_word & 0xc) == 4)
  {
    factor_f = *data_ptr;
    scale_f = (float) FUN_001220fc(factor_f, GenMulF(scale_f, 0.017453292f), gen_data_004d9bb0);
    *data_ptr = GenAddF(factor_f, scale_f);
    scale_f = value->f32_80;
  }
  factor_f = gen_data_0048688c;
  offset_f = 0.5f;
  *GT_LOAD_P(float, frame.slot_54) = GenAddF(*GT_LOAD_P(float, frame.slot_54), GenMulF(GenMulF(GenMulF(frame.slot_cc, scale_f), 0.5f), 0.017453292f));
  *data_ptr = GenSubF(*data_ptr, GenMulF(GenMulF(GenMulF(frame.slot_c8, value->f32_80), 0.5f), 0.017453292f));
  limit_f = value->f32_414;
  weight_f = GenMulF(value->f32_80, 0.017453292f);
  factor_f = GenMulF(limit_f, factor_f);
  scale_f = (float) FUN_00362604(weight_f);
  factor_f = GenDivF(factor_f, scale_f);
  value->f32_84 = factor_f;
  if (factor_f < limit_f)
  {
    value->f32_84 = limit_f;
  }
  if (1000.0f < value->f32_84)
  {
    value->f32_84 = GenBitsF32((u32) 0x447a0000);
  }
  scale_f = (float) FUN_00362604(GenMulF(weight_f, offset_f));
  value->f32_8c = GenBitsF32((u32) gt_fpu_trunc_w(GenMulF(GenDivF(gen_fdata_00486888, GenAddF(scale_f, scale_f)), gen_fdata_00486880)));
  FUN_0034a648(call_ptr);
  frame.slot_68 = value->f32_58;
  frame.slot_70 = value->f32_50;
  frame.slot_6c = value->f32_54;
  frame.slot_a0 = 0x3f800000;
  frame.slot_90 = 0;
  frame.slot_80 = 0;
  frame.slot_9c = 0;
  frame.slot_8c = 0x3f800000;
  frame.slot_7c = 0;
  frame.slot_98 = 0;
  frame.slot_88 = 0;
  frame.slot_78 = 0x3f800000;
  frame.slot_94 = 0;
  frame.slot_84 = 0;
  frame.slot_74 = 0;
  frame.slot_64 = 0x3f800000;
  FUN_0034a9d4(call_ptr, &frame.slot_a0);
  FUN_0034b3b0(*GT_LOAD_P(float, frame.slot_54), call_ptr);
  FUN_0034b2e4(*data_ptr, call_ptr);
  FUN_0034b47c(-(*GT_LOAD_P(float, frame.slot_58)), call_ptr);
  frame.slot_140 = 0x3f800000;
  frame.slot_14c = 0;
  frame.slot_148 = 0;
  frame.slot_144 = 0;
  FUN_00346774(((Arg0Object_49c61c *) ((void *) value + 0x1e4)), call_ptr, &frame.slot_14c);
  aux_ptr = GT_LOAD_P(void, gen_ptr_0048687c);
  GT_STORE_P(value->ptr_410 , (void *) GT_LOAD_P(void, gen_ptr_0048687c));
  if ((item_ptr->u32_0 & 0x1000) != 0)
  {
    value->u32_410 = ((u32) ((__UINTPTR_TYPE__) aux_ptr)) | 0x80;
  }
  return;
}
