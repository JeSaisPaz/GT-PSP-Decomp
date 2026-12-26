/* GT PSP EBOOT 0x00140aac - leaf helper */
#include "p2r9g_b05_00.h"
#include "../include/gt_fpu.h"
void p2r9g_p2r9g_b05_00_00140aac(Arg0Object_81df27 *value, float *object2, float *object3, float *object4, float *object5, float *object6)
{
  Frame_00140aac frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  void *cursor;
  LocalView_p2r9g_b05_00_00140aac_tmp2 *object_ptr;
  void *scan_ptr;
  LocalView_p2r9g_b05_00_00140aac_tmp4 *item_ptr;
  s8 *aux_ptr;
  s32 offset;
  LocalView_p2r9g_b05_00_00140aac_ptr2 *node_ptr;
  s16 *temp_ptr;
  LocalView_p2r9g_b05_00_00140aac_fval *record_ptr;
  LocalView_p2r9g_b05_00_00140aac_ptr4 *owner_ptr;
  float *walk_ptr;
  LocalView_p2r9g_b05_00_00140aac_ptr5 *target_ptr;
  s32 *offset_ptr;
  s32 index;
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
  float amount_f;
  float gain_f;
  float output_f;
  float output_f_1;
  float output_f_2;
  offset = 0;
  scan_ptr = 0;
  GT_STORE_P(frame.slot_74 , (void *) object3);
  GT_STORE_P(frame.slot_70 , (void *) object4);
  GT_STORE_P(frame.slot_6c , (void *) object5);
  GT_STORE_P(frame.slot_68 , (void *) object6);
  cursor = (void *) FUN_00140a70();
  FUN_001426a0(cursor, 0xffffffff, 0);
  item_ptr = (void *) value;
  do
  {
    *((s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_128))))) = offset << 1;
    object_ptr = (void *) FUN_0013e68c(value, offset << 1, 0);
    *((u32 *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_110)))) + 8)) = item_ptr->u32_13d0;
    GT_STORE_P(*((GT_PTR32(void) *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_128)))) + 8)), (void *) object_ptr);
    offset = offset + 1;
    *((u32 *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_128)))) + 0x10)) = 2;
    *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_110))))) = 0x40000000;
    record_ptr = ((void *) item_ptr) + 0x1350;
    range_f = GenBitsF32((u32) item_ptr->u32_1398);
    item_ptr = ((void *) item_ptr) + 4;
    *((float *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_110)))) + 0x10)) = GenMulF(object_ptr->f32_8, record_ptr->f32_0);
    range_f = FUN_003459b8(range_f);
    rate_f = frame.slot_110[0];
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[1]);
    *((u32 *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_110)))) + 0x18)) = gt_fpu_bits(range_f);
    scan_ptr = scan_ptr + 4;
  }
  while (offset != 2);
  value_f = GenDivF(GenSubF(value->f32_1360, 33.333336f), 66.66667f);
  frame.slot_9c = GenAddF(value->f32_5c, value->f32_13f8);
  if (1.0f < value_f)
  {
    value_f = 1.0f;
  }
  else
    if (value_f < 0.0f)
  {
    value_f = 0.0f;
  }
  GT_STORE_P(frame.slot_ac , (void *) (cursor + 4));
  *object2 = value_f;
  aux_ptr = (void *) (&value->u8_270);
  temp_ptr = &value->s16_170;
  frame.slot_b0 = value->f32_2f4;
  frame.slot_a0 = 0.0f;
  if (0 < value->s16_170)
  {
    frame.slot_78 = frame.slot_110[2];
    item_ptr = 0;
    frame.slot_7c = frame.slot_110[3];
    GT_STORE_P(frame.slot_80 , (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[0]));
    frame.slot_84 = frame.slot_110[4];
    cursor = ((LocalView_p2r9g_b05_00_00140aac_ptr4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[2]) + 0x224));
    scan_ptr = ((LocalView_p2r9g_b05_00_00140aac_ptr4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[3]) + 0x224));
    frame.slot_e0 = frame.slot_110[5];
    frame.slot_dc = frame.slot_110[6];
    frame.slot_d8 = frame.slot_110[7];
    node_ptr = (void *) temp_ptr;
    value_f = frame.slot_110[1];
    do
    {
      frame.slot_130 = node_ptr->f32_c;
      frame.slot_12c = 1.0f;
      FUN_00157bd8(aux_ptr, &frame.slot_130, &frame.slot_12c);
      range_f = FUN_00147f60(frame.slot_130, temp_ptr, 0);
      factor_f = (float) FUN_00147ff4(range_f, frame.slot_130, temp_ptr);
      limit_f = value->f32_1408;
      scale_f = GenDivF(frame.slot_130, frame.slot_b0);
      level_f = value->f32_1400;
      factor_f = GenMulF(frame.slot_b0, factor_f);
      ratio_f = GenMulF(scale_f, scale_f);
      amount_f = GenMulF(ratio_f, value->f32_1404);
      weight_f = (float) FUN_001427ac(scale_f, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_1, frame.slot_ac));
      weight_f = GenMulF(weight_f, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_1, frame.slot_ac)->f32_148);
      offset = FUN_00157ba4(aux_ptr);
      scale_f = 0.0f;
      if (offset != 0)
      {
        factor_f = GenMulF(factor_f, frame.slot_12c);
      }
      output_f_2 = 0.0f;
      amount_f = GenAddF(amount_f, frame.slot_78);
      limit_f = GenAddF(GenMulF(ratio_f, limit_f), frame.slot_7c);
      offset = 3;
      do
      {
        scale_f = GenDivF(GenMulF(frame.slot_9c, scale_f), value->f32_18);
        offset_f = GenSubF(amount_f, scale_f);
        if (offset_f < output_f_2)
        {
          offset_f = 0.0f;
        }
        output_f_1 = GenAddF(GenDivF(GenAddF(scale_f, limit_f), value_f), value->f32_418);
        output_f = GenAddF(GenDivF(offset_f, rate_f), value->f32_3a4);
        range_f = FUN_00142c58(output_f, value, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_80));
        delta_f = FUN_00142c58(output_f_1, value, object_ptr);
        scale_f = (float) FUN_3a0a_001427ac(range_f, cursor);
        scale_f = GenMulF(frame.slot_84, scale_f);
        offset_f = value->f32_137c;
        time_f = (float) FUN_3a0a_001427ac(delta_f, scan_ptr);
        gain_f = GenMulF(GenMulF(rate_f, GenMulF(output_f, GenMulF(scale_f, offset_f))), frame.slot_dc);
        offset_f = GenMulF(GenMulF(value_f, GenMulF(output_f_1, GenMulF(GenMulF(frame.slot_e0, time_f), value->f32_1380))), frame.slot_d8);
        scale_f = offset_f;
        if (((*aux_ptr) != '\0') && ((scale_f = gain_f, (*aux_ptr) != '\x01')))
        {
          scale_f = GenAddF(gain_f, offset_f);
        }
        offset_f = GenSubF(factor_f, GenAddF(GenMulF(ratio_f, level_f), GenMulF(weight_f, GenAddF(output_f, output_f_1))));
        offset = offset + (-1);
        if (offset_f <= scale_f)
        {
          scale_f = offset_f;
        }
      }
      while (offset != 0);
      if (frame.slot_a0 < scale_f)
      {
        frame.slot_a0 = scale_f;
      }
      item_ptr = ((void *) item_ptr) + 1;
      node_ptr = ((void *) node_ptr) + 4;
    }
    while (((s32) (((u32) ((__UINTPTR_TYPE__) item_ptr)))) < ((s32) ((*temp_ptr))));
  }
  rate_f = GenMulF(GenDivF(frame.slot_a0, value->f32_13cc), 0.5f);
  if (1.0f < rate_f)
  {
    rate_f = 1.0f;
  }
  else
    if (rate_f < 0.0f)
  {
    rate_f = 0.0f;
  }
  value_f = 0.0f;
  GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_74)->u32_0 = gt_fpu_bits(rate_f);
  index = 3;
  weight_f = 0.0f;
  factor_f = value->f32_13cc;
  frame.slot_a4 = GenMulF(value->f32_1404, 2500.0005f);
  rate_f = GenMulF(value->f32_1408, 2500.0005f);
  GT_STORE_P(frame.slot_cc , (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[0]));
  frame.slot_94 = GenAddF(frame.slot_a4, frame.slot_110[2]);
  GT_STORE_P(frame.slot_d0 , (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[1]));
  frame.slot_98 = GenAddF(rate_f, frame.slot_110[3]);
  GT_STORE_P(frame.slot_88 , (void *) (((LocalView_p2r9g_b05_00_00140aac_ptr4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[2]) + 0x224))));
  GT_STORE_P(frame.slot_90 , (void *) (((LocalView_p2r9g_b05_00_00140aac_ptr4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[3]) + 0x224))));
  frame.slot_d4 = frame.slot_110[4];
  frame.slot_8c = frame.slot_110[5];
  scale_f = frame.slot_110[7];
  ratio_f = frame.slot_110[1];
  do
  {
    value_f = GenDivF(GenMulF(frame.slot_9c, value_f), value->f32_18);
    index = index + (-1);
    level_f = GenSubF(frame.slot_98, value_f);
    if (level_f < weight_f)
    {
      level_f = 0.0f;
    }
    amount_f = GenAddF(GenDivF(GenAddF(value_f, frame.slot_94), frame.slot_110[0]), value->f32_3a4);
    output_f_2 = GenAddF(GenDivF(level_f, ratio_f), value->f32_418);
    range_f = FUN_00142c58(amount_f, value, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_cc));
    delta_f = FUN_00142c58(output_f_2, value, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_d0));
    value_f = (float) FUN_001427ac(range_f, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_88));
    value_f = GenMulF(frame.slot_d4, value_f);
    level_f = value->f32_137c;
    limit_f = (float) FUN_001427ac(delta_f, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_90));
    value_f = GenAddF(GenMulF(frame.slot_110[0], GenMulF(amount_f, GenMulF(GenMulF(value_f, level_f), frame.slot_110[6]))), GenMulF(ratio_f, GenMulF(output_f_2, GenMulF(GenMulF(GenMulF(frame.slot_8c, limit_f), value->f32_1380), scale_f))));
    if (GenMulF(factor_f, 16.0f) <= value_f)
    {
      value_f = GenMulF(factor_f, 16.0f);
    }
  }
  while (index != 0);
  value_f = GenDivF(GenSubF(GenDivF(value_f, value->f32_13cc), 0.5f), 3.5f);
  if (1.0f < value_f)
  {
    value_f = 1.0f;
  }
  else
    if (value_f < 0.0f)
  {
    value_f = 0.0f;
  }
  GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_70)->u32_0 = gt_fpu_bits(value_f);
  value_f = 0.0f;
  if (GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[4]) == ((void *) ((__INTPTR_TYPE__) 2)))
  {
    value_f = GenAddF(GenMulF(GenMulF(value->f32_28, value->f32_374), frame.slot_110[0]), 0.0f);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[5]) == ((void *) ((__INTPTR_TYPE__) 2)))
  {
    value_f = GenAddF(value_f, GenMulF(GenMulF(value->f32_2c, value->f32_3e8), ratio_f));
  }
  else
    if (GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_ptr4, frame.slot_128[4]) != ((void *) ((__INTPTR_TYPE__) 2)))
  {
    frame.slot_a8 = 0.0f;
    scale_f = value->f32_1c;
    goto label_1;
  }
  factor_f = (float) FUN_00345cc8(GenBitsF32((u32) 0x3c8efa35));
  scale_f = value->f32_1c;
  frame.slot_a8 = GenDivF(GenMulF(frame.slot_9c, 0.017453292f), GenMulF(GenMulF(factor_f, value_f), scale_f));
  label_1:
  value_f = 0.0f;

  frame.slot_b4 = 3;
  label_2:
  factor_f = 0.0f;

  if (0.0f < scale_f)
  {
    factor_f = GenDivF(GenMulF(frame.slot_9c, value_f), scale_f);
  }
  value_f = GenMulF(frame.slot_a8, value_f);
  index = 0;
  frame.slot_110[9] = gt_fpu_from_bits(gen_data_004873b4);
  frame.slot_110[8] = gt_fpu_from_bits(gen_data_004873b0);
  scale_f = rate_f;
  do
  {
    GT_STORE_P(frame.slot_c0 , (void *) ((((u8 *) value) + (index * 0x74)) + 0x3a4));
    GT_STORE_P(frame.slot_c4 , (void *) ((((u8 *) value) + ((1 - index) * 4)) + 0x20));
    GT_STORE_P(frame.slot_c8 , (float *) &frame.slot_110[8 + index]);
    GT_STORE_P(frame.slot_b8 , (LocalView_p2r9g_b05_00_NestedView_00140aac_2 *) (void *) &frame.slot_110[2 + index]);
    offset_ptr = (s32 *) (void *) (((u8 *) frame.slot_128) + ((4 + index) * 4));
    GT_STORE_P(frame.slot_bc , (LocalView_p2r9g_b05_00_NestedView_00140aac_2 *) (void *) &frame.slot_110[index]);
    record_ptr = (void *) ((((u8 *) value) + (index * 4)) + 0x136c);
    target_ptr = (LocalView_p2r9g_b05_00_00140aac_ptr5 *) (void *) (((u8 *) frame.slot_128) + (index * 4));
    walk_ptr = &frame.slot_110[4 + index];
    owner_ptr = (LocalView_p2r9g_b05_00_00140aac_ptr4 *) (void *) (((u8 *) frame.slot_128) + ((2 + index) * 4));
    rate_f = frame.slot_a4;
    do
    {
      weight_f = GenBitsF32((u32) GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_bc)->u32_0);
      rate_f = GenAddF(GenDivF(GenAddF(rate_f, gt_fpu_from_bits(GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_b8)->u32_0)), weight_f), gt_fpu_from_bits(GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_c0)->u32_0));
      if ((*offset_ptr) == 2)
      {
        weight_f = GenSubF(rate_f, GenMulF(factor_f, gt_fpu_from_bits(GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_c4)->u32_0)));
        rate_f = GenAddF(rate_f, GenMulF(factor_f, gt_fpu_from_bits(GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_c4)->u32_0)));
        if (weight_f < 0.0f)
        {
          weight_f = 0.0f;
        }
        cursor = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
        range_f = FUN_00142c58(weight_f, value, cursor);
        delta_f = FUN_00142c58(rate_f, value, cursor);
        scan_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
        offset_f = *walk_ptr;
        level_f = (float) FUN_3a0a_001427ac(range_f, scan_ptr + 0x224);
        cursor = (void *) ((((u8 *) value) + (index * 0xc)) + 0x448);
        limit_f = (float) FUN_001428c0(GenSubF(record_ptr->f32_0, value_f), cursor);
        amount_f = (float) FUN_3a0a_001427ac(delta_f, scan_ptr + 0x224);
        level_f = GenMulF(offset_f, level_f);
        output_f_2 = (float) FUN_001428c0(GenAddF(value_f, record_ptr->f32_0), cursor);
        *GT_LOAD_P(float, frame.slot_c8) = GenAddF(GenMulF(GenMulF(weight_f, level_f), limit_f), GenMulF(GenMulF(GenMulF(rate_f, offset_f), amount_f), output_f_2));
        rate_f = scale_f;
      }
      else
      {
        range_f = FUN_9590_00142c58(rate_f, value, target_ptr->s32_0);
        limit_f = *walk_ptr;
        level_f = (float) FUN_3a0a_001427ac(range_f, GT_LOAD_P(void, owner_ptr->voidptr_0) + 0x224);
        *GT_LOAD_P(float, frame.slot_c8) = GenMulF(GenMulF(GenMulF(GenMulF(weight_f, rate_f), limit_f), level_f), record_ptr->f32_10);
        rate_f = scale_f;
      }
      GT_STORE_P(frame.slot_b8 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_b8)) + 4));
      index = index + 1;
      GT_STORE_P(frame.slot_c8 , (void *) (GT_LOAD_P(float, frame.slot_c8) + 1));
      offset_ptr = offset_ptr + 1;
      GT_STORE_P(frame.slot_bc , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_bc)) + 4));
      target_ptr = (void *) (((u8 *) target_ptr) + 4);
      walk_ptr = walk_ptr + 1;
      GT_STORE_P(frame.slot_c0 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_c0)) + 0x74));
      owner_ptr = (void *) (((u8 *) owner_ptr) + 4);
      record_ptr = (void *) (((u8 *) record_ptr) + 4);
      GT_STORE_P(frame.slot_c4 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00140aac_2, frame.slot_c4)) + (-4)));
      if (1 < ((s32) (((u32) index))))
      {
        frame.slot_b4 = frame.slot_b4 + (-1);
        value_f = GenAddF(frame.slot_110[8], frame.slot_110[9]);
        if (frame.slot_b4 == 0)
        {
          rate_f = GenDivF(GenSubF(GenDivF(value_f, value->f32_13cc), 0.5f), 3.5f);
          if (1.0f < rate_f)
          {
            rate_f = 1.0f;
          }
          else
            if (rate_f < 0.0f)
          {
            rate_f = 0.0f;
          }
          *GT_LOAD_P(float, frame.slot_6c) = rate_f;
          scale_f = GenAddF(GenDivF(frame.slot_94, frame.slot_110[0]), value->f32_3a4);
          factor_f = GenAddF(GenDivF(frame.slot_98, ratio_f), value->f32_418);
          range_f = FUN_00142c58(scale_f, value, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_cc));
          delta_f = FUN_00142c58(factor_f, value, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_d0));
          rate_f = (float) FUN_001427ac(range_f, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_88));
          value_f = GenMulF(GenMulF(rate_f, frame.slot_d4), value->f32_137c);
          rate_f = (float) FUN_001427ac(delta_f, GT_LOAD_P(LocalView_p2r9g_b05_00_00140aac_tmp2, frame.slot_90));
          rate_f = GenAddF(GenDivF(GenAddF(GenMulF(GenMulF(GenMulF(scale_f, GenNegF(value_f)), value->f32_24), frame.slot_110[0]), GenMulF(GenMulF(GenMulF(factor_f, GenMulF(GenMulF(frame.slot_8c, rate_f), value->f32_1380)), value->f32_20), ratio_f)), value->f32_13cc), 0.5f);
          if (1.0f < rate_f)
          {
            rate_f = 1.0f;
          }
          else
            if (rate_f < 0.0f)
          {
            rate_f = 0.0f;
          }
          *GT_LOAD_P(float, frame.slot_68) = rate_f;
          return;
        }
        scale_f = value->f32_1c;
        goto label_2;
      }
      scale_f = rate_f;
    }
    while (index != 0);
  }
  while (1);
}
