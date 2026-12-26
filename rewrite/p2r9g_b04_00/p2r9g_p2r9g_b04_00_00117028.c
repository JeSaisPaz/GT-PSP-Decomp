/* GT PSP EBOOT 0x00117028 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00117028(Arg0Object_4eb57b *value)
{
  Frame_00117028 frame;
  LocalView_p2r9g_b04_00_00117028_ptr *object_ptr;
  s32 state;
  s32 status;
  void *aux_ptr;
  u32 *temp_ptr;
  float *call_ptr;
  float value_f;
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
  s32 mode;
  s32 flag;
  s32 kind;
  s32 result;
  void *data_ptr;
  void *work_ptr;
  u8 *state_ptr;
  limit_f = -1.0f;
  object_ptr = (void *) FUN_001220ec(value);
  scale_f = (float) GT_LOAD_FN(Vcall_00117028_1, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr, 0);
  ratio_f = (float) GT_LOAD_FN(Vcall_00117028_1, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr, 4);
  state = GT_LOAD_FN(Vcall_00117028_2, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 1);
  if (state == 0)
  {
    limit_f = 0.0f;
  }
  mode = GT_LOAD_FN(Vcall_00117028_2, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 2);
  if (mode == 0)
  {
    weight_f = GenMulF(limit_f, limit_f);
  }
  else
  {
    weight_f = 1.0f;
    limit_f = 1.0f;
  }
  rate_f = -1.0f;
  flag = GT_LOAD_FN(Vcall_00117028_2, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 3);
  if (flag == 0)
  {
    rate_f = 0.0f;
  }
  kind = GT_LOAD_FN(Vcall_00117028_2, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 4);
  if (kind == 0)
  {
    delta_f = GenMulF(rate_f, rate_f);
  }
  else
  {
    delta_f = 1.0f;
    rate_f = 1.0f;
  }
  result = GT_LOAD_FN(Vcall_00117028_2, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 0x13);
  status = GT_LOAD_FN(Vcall_00117028_2, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 0x12);
  data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00117028_2, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 0x1a));
  if (data_ptr == 0)
  {
    factor_f = GenMulF(scale_f, scale_f);
    value_f = GenMulF(ratio_f, ratio_f);
  }
  else
  {
    ratio_f = 0.0f;
    scale_f = 0.0f;
    factor_f = 0.0f;
    value_f = 0.0f;
  }
  if (rate_f < 0.0f)
  {
    delta_f = GenNegF(delta_f);
  }
  if (limit_f < 0.0f)
  {
    weight_f = GenNegF(weight_f);
  }
  if (scale_f < 0.0f)
  {
    factor_f = GenNegF(factor_f);
  }
  if (ratio_f < 0.0f)
  {
    value_f = GenNegF(value_f);
  }
  limit_f = 0.0f;
  scale_f = 0.0f;
  if (status == 0)
  {
    scale_f = GenMulF(value_f, 3.0f);
    limit_f = GenMulF(factor_f, 3.0f);
  }
  weight_f = GenMulF(weight_f, 3.0f);
  delta_f = GenMulF(delta_f, 3.0f);
  work_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00117028_2, GT_LOAD_P(Vtable_00117028_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 0x1c));
  call_ptr = &value->f32_60;
  if ((work_ptr != 0) && (result != 0))
  {
    value->f32_80 = GenBitsF32((u32) 0x42180000);
    value->f32_68 = GenBitsF32((u32) 0);
  }
  state_ptr = ((void *) value) + 0x10;
  frame.slot_a0 = 0.0f;
  frame.slot_9c = 1.0f;
  frame.slot_98 = 0.0f;
  frame.slot_94 = 0;
  FUN_00346774(&frame.slot_a0, state_ptr, &frame.slot_a0);
  rate_f = (float) FUN_a96f_00346744(&frame.slot_a0);
  FUN_f959_003466a0(GenDivF(1.0f, GenSqrtF(rate_f)), &frame.slot_a0);
  frame.slot_90 = 0;
  frame.slot_8c = 0;
  frame.slot_88 = 0x3f800000;
  frame.slot_84 = 0;
  FUN_00346774(&frame.slot_90, state_ptr, &frame.slot_90);
  rate_f = (float) FUN_00346744(&frame.slot_90);
  FUN_003466a0(GenDivF(1.0f, GenSqrtF(rate_f)), &frame.slot_90);
  if (result == 0)
  {
    offset_f = value->f32_60;
    time_f = GenNegF(scale_f);
    rate_f = (float) FUN_003622c4(offset_f);
    range_f = value->f32_64;
    value_f = (float) FUN_00362524(range_f);
    level_f = GenMulF(GenMulF(scale_f, rate_f), value_f);
    factor_f = (float) FUN_00362524(offset_f);
    time_f = GenMulF(time_f, factor_f);
    value_f = GenMulF(limit_f, value_f);
    factor_f = (float) FUN_003622c4(range_f);
    frame.slot_ac = GenAddF(time_f, 0.0f);
    frame.slot_b0 = GenAddF(GenAddF(level_f, 0.0f), GenMulF(limit_f, factor_f));
    frame.slot_a8 = GenSubF(GenAddF(GenMulF(GenMulF(scale_f, rate_f), factor_f), 0.0f), value_f);
  }
  else
  {
    offset_f = value->f32_64;
    factor_f = 0.0f;
    rate_f = (float) FUN_003622c4(offset_f);
    rate_f = GenMulF(delta_f, rate_f);
    value_f = (float) FUN_00362524(offset_f);
    rate_f = GenAddF(rate_f, factor_f);
    FUN_f959_003466a0(GenNegF(weight_f), &frame.slot_a0);
    frame.slot_b0 = GenAddF(rate_f, frame.slot_a0);
    frame.slot_ac = GenAddF(frame.slot_9c, factor_f);
    scale_f = GenAddF(value->f32_80, GenDivF(scale_f, 3.0f));
    frame.slot_a8 = GenAddF(GenAddF(GenMulF(GenNegF(delta_f), value_f), factor_f), frame.slot_98);
    if (scale_f < 1e-06f)
    {
      scale_f = 1e-06f;
    }
    else
      if (180.0f < scale_f)
    {
      scale_f = 180.0f;
    }
    value->f32_80 = scale_f;
  }
  temp_ptr = (void *) (&value->f32_1e4);
  frame.slot_a4 = 0;
  FUN_00346890(temp_ptr, temp_ptr, &frame.slot_b0);
  if (result == 0)
  {
    scale_f = GenAddF(value->f32_64, GenMulF(delta_f, -0.01f));
    value->f32_64 = scale_f;
    value->f32_60 = GenAddF(value->f32_60, GenMulF(weight_f, -0.01f));
  }
  else
  {
    scale_f = value->f32_64;
    value->f32_68 = GenAddF(value->f32_68, GenMulF(limit_f, -0.01f));
  }
  if (3.1415927f < scale_f)
  {
    value->f32_64 = GenSubF(scale_f, 6.2831855f);
  }
  else
  {
    if ((-3.1415927f) <= scale_f)
    {
      scale_f = *call_ptr;
      goto label_1;
    }
    value->f32_64 = GenAddF(scale_f, 6.2831855f);
  }
  scale_f = *call_ptr;
  label_1:
  if (scale_f < (-3.1415927f))
  {
    scale_f = -3.1415927f;
    *call_ptr = -3.1415927f;
  }

  if (3.1415927f < scale_f)
  {
    *call_ptr = 3.1415927f;
  }
  if (status != 0)
  {
    scale_f = value->f32_a4;
    ratio_f = GenNegF(ratio_f);
    if (scale_f == 0.0f)
    {
      scale_f = 1.0f;
      value->f32_a4 = GenBitsF32((u32) 0x3f800000);
    }
    limit_f = 1.0f;
    if (ratio_f < 0.0f)
    {
      limit_f = -1.0f;
    }
    ratio_f = (float) fn_str_hbinaryreader_00363720(GenBitsF32((u32) 0x3f828f5c), GenMulF(limit_f, GenMulF(ratio_f, ratio_f)));
    value->f32_a4 = GenMulF(scale_f, ratio_f);
  }
  FUN_1eba_0034a648(state_ptr);
  frame.slot_58 = value->f32_1ec;
  frame.slot_60 = *temp_ptr;
  frame.slot_5c = value->f32_1e8;
  frame.slot_54 = 0x3f800000;
  frame.slot_90 = 0x3f800000;
  frame.slot_7c = 0x3f800000;
  frame.slot_68 = 0x3f800000;
  frame.slot_80 = 0;
  frame.slot_70 = 0;
  frame.slot_8c = 0;
  frame.slot_6c = 0;
  frame.slot_88 = 0;
  frame.slot_78 = 0;
  frame.slot_84 = 0;
  frame.slot_74 = 0;
  frame.slot_64 = 0;
  FUN_0034a9d4(state_ptr, &frame.slot_90);
  FUN_c667_0034b3b0(value->f32_64, state_ptr);
  FUN_c667_0034b2e4(*call_ptr, state_ptr);
  FUN_c667_0034b47c(value->f32_68, state_ptr);
  return;
}
