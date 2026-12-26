/* GT PSP EBOOT 0x0011e3b8 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_0011e3b8(Arg0Object_1e4284 *value, u32 value2)
{
  Frame_0011e3b8 frame;
  void *cursor;
  u32 result;
  LocalView_p2r9g_b04_00_0011e3b8_ptr *object_ptr;
  void *scan_ptr;
  float *aux_ptr;
  float *temp_ptr;
  float *call_ptr;
  float *data_ptr;
  s32 offset;
  float *work_ptr;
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
  ratio_f = 0.7f;
  if (value->s32_c != 1)
  {
    ratio_f = 0.3f;
  }
  weight_f = 0.0f;
  rate_f = 2.0f;
  frame.slot_68 = value2;
  for (scan_ptr = 0; cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0011e3b8_1, GT_LOAD_P(Vtable_0011e3b8_obj1, ((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244))->ptr_0)->ptr_8c)(((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244)))), ((s32) (__INTPTR_TYPE__) scan_ptr) < ((s32) (__INTPTR_TYPE__) cursor); scan_ptr = scan_ptr + 1)
  {
    object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244);
    cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0011e3b8_5, GT_LOAD_P(Vtable_0011e3b8_ptr, object_ptr->ptr_0)->ptr_9c)(object_ptr, scan_ptr));
    if (cursor != 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244);
      factor_f = (float) GT_LOAD_FN(Vcall_0011e3b8_6, GT_LOAD_P(Vtable_0011e3b8_ptr, object_ptr->ptr_0)->ptr_a4)(object_ptr, scan_ptr);
      factor_f = GenAbsF(GenDivF(factor_f, 1.5707964f));
      if (1.0f < factor_f)
      {
        factor_f = GenSubF(rate_f, factor_f);
      }
      object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244);
      time_f = (float) GT_LOAD_FN(Vcall_0011e3b8_6, GT_LOAD_P(Vtable_0011e3b8_ptr, object_ptr->ptr_0)->ptr_a8)(object_ptr, scan_ptr);
      weight_f = GenAddF(GenAddF(factor_f, weight_f), GenAbsF(GenMulF(ratio_f, time_f)));
    }
  }

  result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
  ratio_f = (float) FUN_5f0c_0031aff8(result);
  rate_f = 0.5f;
  factor_f = 0.0f;
  time_f = 0.0f;
  if (ratio_f < 0.5f)
  {
    result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
    ratio_f = (float) FUN_5f0c_0031aff8(result);
    time_f = GenMulF(GenMulF(weight_f, GenSubF(ratio_f, rate_f)), 250.0f);
    result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
    ratio_f = (float) FUN_5f0c_0031aff8(result);
    factor_f = GenMulF(GenMulF(weight_f, GenSubF(ratio_f, rate_f)), 250.0f);
  }
  ratio_f = (float) FUN_00122a14(time_f, ((void *) value) + 0x10);
  weight_f = (float) FUN_00122a14(factor_f, ((void *) value) + 0x3c);
  rate_f = (float) GT_LOAD_FN(Vcall_0011e3b8_2, GT_LOAD_P(Vtable_0011e3b8_obj1, ((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244))->ptr_0)->ptr_14)((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244));
  factor_f = 0.083333336f;
  if ((10.0f <= rate_f) && ((factor_f = 1.0f, rate_f <= 120.0f)))
  {
    factor_f = GenDivF(rate_f, 120.0f);
  }
  rate_f = 0.0f;
  scan_ptr = (void *) GT_LOAD_P(void, value->voidptr_c);
  time_f = GenMulF(GenAddF(ratio_f, ratio_f), factor_f);
  ratio_f = 0.0f;
  if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
  {
    object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244);
    ratio_f = 0.0f;
    GT_LOAD_FN(Vcall_0011e3b8_7, GT_LOAD_P(Vtable_0011e3b8_ptr, object_ptr->ptr_0)->ptr_ac)(object_ptr, &frame.slot_110, &frame.slot_10c);
    if (frame.slot_10c != rate_f)
    {
      ratio_f = GenDivF(frame.slot_110, frame.slot_10c);
    }
    object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244);
    level_f = 0.0f;
    GT_LOAD_FN(Vcall_0011e3b8_8, GT_LOAD_P(Vtable_0011e3b8_ptr, object_ptr->ptr_0)->ptr_b0)(object_ptr, frame.slot_108, &frame.slot_104, frame.slot_100, frame.slot_fc, &frame.slot_f8);
    rate_f = (float) GT_LOAD_FN(Vcall_0011e3b8_2, GT_LOAD_P(Vtable_0011e3b8_obj1, ((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244))->ptr_0)->ptr_b4)((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244));
    if (1.0f < rate_f)
    {
      rate_f = (float) GT_LOAD_FN(Vcall_0011e3b8_2, GT_LOAD_P(Vtable_0011e3b8_obj1, ((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244))->ptr_0)->ptr_b4)((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244));
      level_f = GenMulF(ratio_f, GenAbsF(GenDivF(GenMulF(frame.slot_104, frame.slot_f8), rate_f)));
    }
    result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
    ratio_f = (float) FUN_5f0c_0031aff8(result);
    result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
    rate_f = (float) FUN_5f0c_0031aff8(result);
    delta_f = 250.0f;
    rate_f = GenMulF(level_f, GenSubF(rate_f, 0.5f));
    ratio_f = (float) FUN_00122a14(GenMulF(GenMulF(level_f, GenSubF(ratio_f, 0.5f)), 250.0f), ((void *) value) + 0xc0);
    ratio_f = GenMulF(ratio_f, 0.03f);
    rate_f = (float) FUN_00122a14(GenMulF(rate_f, delta_f), ((void *) value) + 0xec);
    rate_f = GenMulF(rate_f, 0.1f);
    scan_ptr = (void *) GT_LOAD_P(void, value->voidptr_c);
  }
  delta_f = 0.0f;
  level_f = 0.0f;
  cursor = 0;
  if (scan_ptr != 0)
  {
    delta_f = 0.9f;
    offset_f = 0.9f;
    level_f = (float) GT_LOAD_FN(Vcall_0011e3b8_2, GT_LOAD_P(Vtable_0011e3b8_obj1, ((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244))->ptr_0)->ptr_b8)((LocalView_p2r9g_b04_00_0011e3b8_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244));
    if (value->s32_c != 2)
    {
      delta_f = 0.1f;
      offset_f = 0.1f;
    }
    result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
    value_f = (float) FUN_5f0c_0031aff8(result);
    result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
    scale_f = (float) FUN_5f0c_0031aff8(result);
    scale_f = GenMulF(level_f, GenSubF(scale_f, 0.5f));
    level_f = (float) FUN_00122ea0(GenMulF(offset_f, GenMulF(level_f, GenSubF(value_f, 0.5f))), GenBitsF32((u32) 0x3f800000), ((void *) value) + 0x118);
    delta_f = (float) FUN_00122ea0(GenMulF(delta_f, scale_f), GenBitsF32((u32) 0x3f800000), ((void *) value) + 0x174);
    cursor = (void *) GT_LOAD_P(void, value->voidptr_c);
  }
  offset_f = 0.0f;
  value_f = 0.0f;
  if (cursor == ((void *) ((__INTPTR_TYPE__) 2)))
  {
    GT_STORE_P(frame.slot_70 , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, value->ptr_8)->voidptr_244));
    offset = 0;
    work_ptr = (void *) frame.slot_f4;
    GT_STORE_P(frame.slot_6c , (u32 *) (((u8 *) value) + 0x1d0));
    offset_f = 1.0f;
    cursor = (Arg0Object_1e4284 *) (((u8 *) value) + 0x264);
    GT_LOAD_FN(Vcall_0011e3b8_3, GT_LOAD_P(Vtable_0011e3b8_obj2, ((LocalView_p2r9g_b04_00_0011e3b8_obj2 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, frame.slot_70))->ptr_0)->ptr_24)(frame.slot_b8, GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, frame.slot_70));
    frame.slot_d8 = frame.slot_b8[0];
    frame.slot_d4 = frame.slot_b8[1];
    frame.slot_d0 = frame.slot_b8[2];
    frame.slot_cc = frame.slot_b8[3];
    FUN_50e3_003468d4(&frame.slot_d8, &frame.slot_d8, GT_LOAD_P(u32, frame.slot_6c));
    frame.slot_c8 = frame.slot_d8;
    frame.slot_c4 = frame.slot_d4;
    frame.slot_c0 = frame.slot_d0;
    frame.slot_bc = frame.slot_cc;
    FUN_003466d4(gen_fdata_004d9d68, &frame.slot_c8);
    frame.slot_98[0] = frame.slot_c8;
    frame.slot_98[1] = (float) frame.slot_c4;
    frame.slot_98[2] = (float) frame.slot_c0;
    frame.slot_98[3] = (float) frame.slot_bc;
    scan_ptr = (Arg0Object_1e4284 *) (((u8 *) value) + 0x1e0);
    do
    {
      aux_ptr = (float *) (((u8 *) frame.slot_b8) + (offset * 4));
      value_f = GenDivF(*aux_ptr, 9.81f);
      data_ptr = (float *) (((u8 *) frame.slot_98) + (offset * 4));
      temp_ptr = (float *) (((u8 *) frame.slot_a8) + (offset * 4));
      call_ptr = (float *) (((u8 *) frame.slot_88) + (offset * 4));
      offset = offset + 1;
      *temp_ptr = value_f;
      value_f = (float) FUN_00363418(GenAddF(GenAbsF(value_f), offset_f));
      *temp_ptr = value_f;
      if ((*aux_ptr) < 0.0f)
      {
        *temp_ptr = GenNegF(value_f);
      }
      value_f = (float) FUN_00363418(GenAddF(GenMulF(GenAbsF(*data_ptr), 0.5f), offset_f));
      *call_ptr = value_f;
      if ((*data_ptr) < 0.0f)
      {
        *call_ptr = GenNegF(value_f);
      }
      value_f = (float) GT_LOAD_FN(Vcall_0011e3b8_4, GT_LOAD_P(Vtable_0011e3b8_obj3, ((LocalView_p2r9g_b04_00_0011e3b8_obj3 *) (((u8 *) value) + 0x1e0))->ptr_0)->ptr_14)(GenMulF(*temp_ptr, 0.17453292f), scan_ptr);
      object_ptr = (void *) (((u8 *) value) + 0x264);
      value = (Arg0Object_1e4284 *) (((u8 *) value) + 0x2c);
      scale_f = (float) GT_LOAD_FN(Vcall_0011e3b8_4, GT_LOAD_P(Vtable_0011e3b8_ptr, object_ptr->ptr_0)->ptr_14)(GenMulF(*call_ptr, 0.02617994f), cursor);
      cursor = ((void *) cursor) + 0x2c;
      *work_ptr = GenAddF(value_f, scale_f);
      work_ptr = (float *) (((u8 *) work_ptr) + 4);
      scan_ptr = ((void *) scan_ptr) + 0x2c;
    }
    while (offset != 3);
    GT_LOAD_FN(Vcall_0011e3b8_3, GT_LOAD_P(Vtable_0011e3b8_obj2, ((LocalView_p2r9g_b04_00_0011e3b8_obj2 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, frame.slot_70))->ptr_0)->ptr_24)((float *) (((u8 *) frame.slot_f4) + 12), GT_LOAD_P(LocalView_p2r9g_b04_00_0011e3b8_ptr, frame.slot_70));
    GT_LOAD_P(u32, frame.slot_6c)[0] = gt_fpu_bits(frame.slot_f4[3]);
    GT_LOAD_P(u32, frame.slot_6c)[3] = frame.slot_dc;
    GT_LOAD_P(u32, frame.slot_6c)[1] = frame.slot_e4;
    GT_LOAD_P(u32, frame.slot_6c)[2] = frame.slot_e0;
    offset_f = frame.slot_f4[1];
    value_f = frame.slot_f4[0];
  }
  FUN_c667_fixed4607_0034b3b0(GenMulF(GenAddF(GenAddF(GenAddF(value_f, level_f), ratio_f), time_f), 0.017453292f), frame.slot_68);
  FUN_c667_fixed4607_0034b2e4(GenMulF(GenAddF(GenAddF(GenAddF(offset_f, delta_f), rate_f), GenMulF(GenMulF(weight_f, 8.0f), factor_f)), 0.017453292f), frame.slot_68);
  return;
}
