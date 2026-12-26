/* GT PSP EBOOT 0x00110268 - leaf helper */
#include "p2r9s_b04_00.h"
void fn_str_backfire_00110268(Arg0Object_5ff296 *value, u32 value2, s32 *object3)
{
  Frame_00110268 frame;
  u8 state;
  u8 status;
  LocalView_p2r9s_b04_00_00110268_tmp *object_ptr;
  LocalView_p2r9s_b04_00_00110268_ptr *item_ptr;
  LocalView_p2r9s_b04_00_00110268_ptr2 *node_ptr;
  s8 mode;
  u8 flag;
  u32 offset;
  u32 kind;
  s8 *aux_ptr;
  LocalView_p2r9s_b04_00_00110268_ptr4 *record_ptr;
  void *cursor;
  LocalView_p2r9s_b04_00_00110268_ptr5 *owner_ptr;
  LocalView_p2r9s_b04_00_00110268_ptr6 *target_ptr;
  LocalView_p2r9s_b04_00_00110268_tmp5 *slot_ptr;
  LocalView_p2r9s_b04_00_00110268_ptr7 *entry_ptr;
  void *temp_ptr;
  LocalView_p2r9s_b04_00_00110268_ptr8 *context_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  u8 *value_bytes = (u8 *) value;
  frame.slot_64 = value2;
  GT_STORE_P(frame.slot_60 , (void *) object3);
  FUN_003304e0(value);
  if (value->u8_28 == '\0')
  {
    if ('\x02' < (s8) value->u8_2d)
      goto label_1;
    fn_str_backfire_0010dfac(value, frame.slot_64, GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60));
    mode = value->u8_2a;
  }
  else
  {
    mode = value->u8_2a;
  }
  if (mode != '\0')
  {
    value->u8_2a = 0;
    value->u8_134 = 0;
    value->u8_14c = 1;
    value->u8_164 = 1;
    value->f32_138 = GenBitsF32((u32) 0);
    value->u8_17c = 1;
    value->f32_150 = GenBitsF32((u32) 0);
    value->u8_194 = 1;
    value->f32_168 = GenBitsF32((u32) 0);
    value->u8_2e = 0xff;
    value->f32_180 = GenBitsF32((u32) 0);
  }
  FUN_fix7dea33_002b49fc(frame.slot_64);
  FUN_fix7dea33_002b49bc(frame.slot_64);
  GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_10)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), &frame.slot_140);
  FUN_002b49c4(gt_fpu_from_bits(frame.slot_140), gt_fpu_from_bits(frame.slot_13c), gt_fpu_from_bits(frame.slot_138), frame.slot_64);
  GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_18)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), &value->f32_1b0);
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00110268_2_a, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_38)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), 0));
  if (object_ptr == 0)
  {
    frame.slot_168 = value->f32_1b8;
    frame.slot_170 = value->f32_1b0;
    frame.slot_16c = value->f32_1b4;
  }
  else
  {
    FUN_fixa0436c_0010d594(&frame.slot_170, value);
  }
  FUN_002b49cc(frame.slot_170, frame.slot_16c, frame.slot_168, frame.slot_64);
  GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_14)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), &frame.slot_158);
  FUN_002b49f4(frame.slot_64, &frame.slot_158);
  frame.slot_164 = 0;
  frame.slot_160 = 0;
  frame.slot_15c = 0;
  scale_f = GT_LOAD_FN(Vcall_00110268_2_f, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_7c)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), 0);
  value->f32_120 = scale_f;
  GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_8c)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), &frame.slot_158);
  ratio_f = frame.slot_14c;
  if (frame.slot_150 < 0.0f)
  {
    ratio_f = GenNegF(frame.slot_148);
  }
  weight_f = 1.0f;
  value_f = 0.0f;
  if (ratio_f != 0.0f)
  {
    value_f = GenDivF(frame.slot_150, ratio_f);
    weight_f = -1.0f;
    if (0.0f <= value_f)
    {
      weight_f = 1.0f;
    }
  }
  factor_f = 0.0f;
  ratio_f = (float) FUN_00380a2c(GenAbsF(value_f), GenBitsF32((u32) 0x3f000000));
  value->f32_180 = GenMulF(weight_f, ratio_f);
  value->f32_168 = GenMulF(weight_f, ratio_f);
  ratio_f = frame.slot_150;
  if (frame.slot_150 < factor_f)
  {
    ratio_f = factor_f;
  }
  value_f = GenDivF(GenMulF(GenMulF(value->f32_198, 9.80665f), 716.2f), value->f32_1a0);
  if (value_f <= factor_f)
  {
    label_1:
    FUN_0033057c(value);

    return;
  }
  ratio_f = GenDivF(GenAddF(ratio_f, GenNegF(frame.slot_148)), GenMulF(value_f, 1.05f));
  scale_f = FUN_00345d7c(GenDivF(value->f32_128, value->f32_1a0));
  value->f32_138 = scale_f;
  if (ratio_f < factor_f)
  {
    ratio_f = factor_f;
  }
  scale_f = FUN_00345d7c(ratio_f);
  mode = value->u8_2d;
  value->f32_150 = scale_f;
  if (mode >= '\x03')
    goto label_2;
  state = value->s8_2f;
  if (state == '\x01')
  {
    state = value->u8_2c;
    label_3:
    if (state == '\0')
    {
      frame.slot_68 = 1;
      goto label_4;
    }

    GT_STORE_P(frame.slot_6c , (void *) gen_arru8_004edbfc);
    frame.slot_68 = 0;
    label_5:
    object_ptr = (LocalView_p2r9s_b04_00_00110268_tmp *) ((__INTPTR_TYPE__) frame.slot_68);

    frame.slot_154 = value->f32_170;
    value_f = value->f32_114;
    ratio_f = value->f32_140;
    frame.slot_54 = frame.slot_68 * 0x80;
    frame.slot_14c = GenAbsF(frame.slot_154);
    frame.slot_150 = GenMulF(frame.slot_154, frame.slot_14c);
    factor_f = ((const float *) (void *) gen_arru8_004e5fa8)[frame.slot_68 * 0x18];
    frame.slot_158 = 1.0f;
    weight_f = (float) FUN_003467ec(&frame.slot_158, gen_arrfloat_004edb90);
    if (0.05f <= weight_f)
    {
      if (4.0f <= weight_f)
      {
        weight_f = 4.0f;
        goto label_6;
      }
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_d4);
    }
    else
    {
      weight_f = 0.05f;
      label_6:
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_d4);

    }
    weight_f = GenMulF(weight_f, GenMulF(GenMulF(ratio_f, value_f), factor_f));
    scale_f = value->f32_128;
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, ((void *) value) + 0x7b4);
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_34)(record_ptr, GT_LOAD_P(u32, frame.slot_6c));
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(scale_f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(weight_f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
    }
    frame.slot_154 = value->f32_188;
    value_f = value->f32_118;
    ratio_f = value->f32_158;
    frame.slot_14c = GenAbsF(frame.slot_154);
    frame.slot_150 = GenMulF(frame.slot_154, frame.slot_14c);
    factor_f = *((float *) ((gen_arru8_004e5fac + frame.slot_54) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * (-0x20))));
    frame.slot_158 = 1.0f;
    weight_f = (float) FUN_003467ec(&frame.slot_158, gen_arrfloat_004edb58);
    if (0.05f <= weight_f)
    {
      if (4.0f <= weight_f)
      {
        weight_f = 4.0f;
        goto label_7;
      }
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr6, value->ptr_dc);
    }
    else
    {
      weight_f = 0.05f;
      label_7:
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr6, value->ptr_dc);

    }
    weight_f = GenMulF(weight_f, GenMulF(GenMulF(ratio_f, value_f), factor_f));
    scale_f = value->f32_128;
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, ((void *) value) + 0x7cc);
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_34)(record_ptr, ((void *) value) + 0x7d8);
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(scale_f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(weight_f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
    }
  }
  else
  {
    if (state < '\x02')
    {
      if (state == '\0')
      {
        state = value->u8_2c;
        goto label_3;
      }
    }
    else
      if (state < '\x04')
    {
      frame.slot_68 = 3;
      if (value->u8_2c != '\0')
      {
        frame.slot_68 = 2;
      }
      goto label_4;
    }
    label_2:
    frame.slot_68 = 4;

    label_4:
    GT_STORE_P(frame.slot_6c , (void *) (((void *) value) + 0x7c0));

    if (mode < '\x03')
      goto label_5;
    if (value->s8_2e != mode)
    {
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_d4);
      if (record_ptr != 0)
      {
        GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, ((void *) value) + 0x7c0);
        GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
      }
      mode = value->u8_30;
      if ('\0' < mode)
      {
        object_ptr = 0;
        target_ptr = (void *) (&value->ptr_dc);
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, target_ptr->ptr_0);
        while (1)
        {
          object_ptr = (LocalView_p2r9s_b04_00_00110268_tmp *) (((u8 *) object_ptr) + 1);
          target_ptr = (LocalView_p2r9s_b04_00_00110268_ptr6 *) (((u8 *) target_ptr) + 8);
          if (record_ptr != 0)
          {
            GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
            GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
            mode = value->u8_30;
          }
          if (mode <= ((s32) ((__INTPTR_TYPE__) object_ptr)))
            break;
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, target_ptr->ptr_0);
        }

      }
    }
  }
  FUN_0010d044((Arg0Object_5ff296 *) (value_bytes + 0x120));
  FUN_0010d044((Arg0Object_5ff296 *) (value_bytes + 0x138));
  FUN_0010d044((Arg0Object_5ff296 *) (value_bytes + 0x150));
  FUN_0010d044((Arg0Object_5ff296 *) (value_bytes + 0x168));
  FUN_0010d044((Arg0Object_5ff296 *) (value_bytes + 0x180));
  object_ptr = (LocalView_p2r9s_b04_00_00110268_tmp *) ((__INTPTR_TYPE__) frame.slot_68);
  mode = value->u8_2d;
  if (mode < '\x02')
  {
    frame.slot_54 = frame.slot_68 << 7;
    GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_110)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), frame.slot_110);
    slot_ptr = (LocalView_p2r9s_b04_00_00110268_tmp5 *) ((__INTPTR_TYPE__) (frame.slot_54 + (((s32) ((__INTPTR_TYPE__) object_ptr)) * (-0x20))));
    frame.slot_e0 = GenMulF(frame.slot_e0, *((float *) gt_ptr_from_u32(gt_u32_from_ptr(gen_arru8_004e5fa8) + gt_u32_from_ptr(slot_ptr) + (0x4e5fc8 - 0x4e5fa8))));
    if (frame.slot_68 == 0)
    {
      frame.slot_e0 = GenMulF(frame.slot_e0, value->f32_7b0);
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_e4);
    frame.slot_13c = 0x3f4ccccd;
    frame.slot_138 = 0x3fc00000;
    frame.slot_140 = 0;
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, &frame.slot_140);
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(frame.slot_dc, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(frame.slot_e0, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_ec);
    temp_ptr = (Arg0Object_5ff296 *) (value_bytes + 0x7b4);
    ratio_f = GenMulF(frame.slot_f4, *((float *) gt_ptr_from_u32(gt_u32_from_ptr(gen_arru8_004e5fa8) + gt_u32_from_ptr(slot_ptr) + (0x4e5fb0 - 0x4e5fa8))));
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, temp_ptr);
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_34)(record_ptr, GT_LOAD_P(u32, frame.slot_6c));
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(frame.slot_f0, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(ratio_f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
    }
    scale_f = GenBitsF32((u32) frame.slot_f8);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_f4);
    ratio_f = GenMulF(frame.slot_fc, *((float *) gt_ptr_from_u32(gt_u32_from_ptr(gen_arru8_004e5fa8) + gt_u32_from_ptr(slot_ptr) + (0x4e5fb8 - 0x4e5fa8))));
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, temp_ptr);
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_34)(record_ptr, GT_LOAD_P(u32, frame.slot_6c));
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(scale_f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(ratio_f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_fc);
    if ((frame.slot_ec <= 0.0f) || ((ratio_f = GenMulF(frame.slot_ec, *((float *) gt_ptr_from_u32(gt_u32_from_ptr(gen_arru8_004e5fa8) + gt_u32_from_ptr(slot_ptr) + (0x4e5fb4 - 0x4e5fa8))))) <= 0.0f))
    {
      label_8:
      if (record_ptr != 0)
      {
        GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, temp_ptr);
        GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_34)(record_ptr, GT_LOAD_P(u32, frame.slot_6c));
      }

    }
    else
      if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(ratio_f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(1.0f, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_8, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_28)(record_ptr, 1);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_fc);
      goto label_8;
    }
    frame.slot_154 = 1.0f;
    frame.slot_158 = 0.0f;
    frame.slot_150 = 0.0f;
    frame.slot_14c = gt_fpu_from_bits(gt_fpu_bits(frame.slot_14c) & 0xffffff00);
    slot_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00110268_2, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_ac)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60)));
    if (((s32) (((u32) ((__UINTPTR_TYPE__) slot_ptr)))) < 1)
    {
      label_9:
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_104);

      label_10:
      if (record_ptr != 0)
      {
        GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, (Arg0Object_5ff296 *) (value_bytes + 0x7e4));
        GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_34)(record_ptr, (Arg0Object_5ff296 *) (value_bytes + 0x7f0));
      }

    }
    else
    {
      ratio_f = 0.0f;
      cursor = 0;
      temp_ptr = (void *) ((__INTPTR_TYPE__) (-1));
      value_f = 0.0f;
      do
      {
        GT_LOAD_FN(Vcall_00110268_3, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_a8)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), &frame.slot_158, cursor);
        if ((((u32) GenLoadLE(&frame.slot_14c, 0, 1)) != '\0') && ((value_f = GenAddF(value_f, GenMulF(frame.slot_154, frame.slot_154)), ratio_f < frame.slot_154)))
        {
          temp_ptr = cursor;
          ratio_f = frame.slot_154;
        }
        cursor = cursor + 1;
      }
      while (slot_ptr != cursor);
      if (((s32) ((__UINTPTR_TYPE__) temp_ptr)) < 0)
        goto label_9;
      GT_LOAD_FN(Vcall_00110268_3, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_b0)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), &frame.slot_140, temp_ptr);
      value->f32_7e4 = GenBitsF32((u32) frame.slot_140);
      value->f32_7ec = GenBitsF32((u32) frame.slot_138);
      value->f32_7e8 = GenBitsF32((u32) frame.slot_13c);
      value->f32_7f0 = GenBitsF32((u32) frame.slot_134);
      value->f32_7f4 = GenBitsF32((u32) frame.slot_130);
      value->f32_7f8 = GenBitsF32((u32) frame.slot_12c);
      value_f = GenMulF(GenMulF(GenSqrtF(value_f), value->f32_118), *((float *) ((gen_arru8_004e5fac + frame.slot_54) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * (-0x20)))));
      FUN_0010df48(frame.slot_64, (Arg0Object_5ff296 *) (value_bytes + 0x104), gen_str_0049da04);
      ratio_f = (float) FUN_0031acfc(GenBitsF32((u32) 0x3f000000));
      ratio_f = GenAddF(ratio_f, 0.6f);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_104);
      if (value_f <= 0.0f)
        goto label_10;
      if (record_ptr != 0)
      {
        GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(value_f, record_ptr, 0, 0, 0);
        GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(ratio_f, record_ptr, 0, 0, 0);
        GT_LOAD_FN(Vcall_00110268_8, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_28)(record_ptr, 1);
        GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
        GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_104);
        goto label_10;
      }
    }
    if (0.0f < frame.slot_d8)
    {
      if (frame.slot_68 == 0)
      {
        aux_ptr = (void *) gen_str_0049da10;
      }
      else
      {
        aux_ptr = (void *) gen_str_0049da18;
      }
      scale_f = GenBitsF32((u32) 0x3f733333);
      FUN_0010df48(frame.slot_64, (Arg0Object_5ff296 *) (value_bytes + 0x10c), aux_ptr);
      if (gen_u8_004edba0 == 0)
      {
        scale_f = GenBitsF32((u32) 0x3f866666);
      }
      gen_u8_004edba0 = gen_u8_004edba0 ^ 1;
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_10c);
      ratio_f = GenMulF(frame.slot_d8, *((float *) (((u8 *) gen_arrfloat_004e5fbc) + (frame.slot_54 + (((s32) ((__INTPTR_TYPE__) object_ptr)) * (-0x20))))));
      if (ratio_f <= 0.0f)
        goto label_11;
      if (record_ptr != 0)
      {
        GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(ratio_f, record_ptr, 0, 0, 0);
        GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(scale_f, record_ptr, 0, 0, 0);
        GT_LOAD_FN(Vcall_00110268_8, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_28)(record_ptr, 1);
        GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
        GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
        goto label_11;
      }
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_10c);
    }
    else
    {
      label_11:
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_10c);

    }
    if (record_ptr == 0)
    {
      mode = value->u8_2d;
    }
    else
    {
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, &frame.slot_164);
      mode = value->u8_2d;
    }
  }
  else
  {
    if (value->s8_2e == mode)
    {
      value->s8_2e = mode;
      goto label_12;
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_e4);
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_ec);
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_f4);
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_fc);
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_104);
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, value->ptr_10c);
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
      GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
    }
    mode = value->u8_2d;
  }
  if (mode < '\x02')
  {
    frame.slot_58 = GenBitsF32((u32) gen_data_004d991c);
    frame.slot_48 = frame.slot_68 * 0x18;
    GT_STORE_P(frame.slot_5c , (void *) (((float *) (void *) gen_arru8_004e5fa8) + (frame.slot_68 * 0x18)));
    object_ptr = (void *) (((Arg0Object_5ff296 *) ((void *) value + 0x800)));
    frame.slot_70 = 0;
    frame.slot_4c = 0;
    do
    {
      frame.slot_74 = ((s32) ((__INTPTR_TYPE__) gen_arru8_004edba8)) + frame.slot_4c;
      value_f = GenAddF(GenMulF((float) frame.slot_70, 0.05f), 0.925f);
      record_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00110268_4, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_44)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), frame.slot_70));
      item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00110268_4, GT_LOAD_P(Vtable_00110268_obj1, ((LocalView_p2r9s_b04_00_00110268_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60))->ptr_0)->ptr_40)(GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, frame.slot_60), frame.slot_70));
      node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00110268_2_a, GT_LOAD_P(Vtable_00110268_ptr, item_ptr->ptr_0)->ptr_3c)(item_ptr, 0));
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_18)(record_ptr, &frame.slot_140);
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr, item_ptr->ptr_0)->ptr_44)(item_ptr, &frame.slot_d4);
      ratio_f = frame.slot_d0;
      if (frame.slot_d0 <= frame.slot_d4)
      {
        ratio_f = frame.slot_d4;
      }
      weight_f = GenAddF(object_ptr->f32_38, object_ptr->f32_38);
      if (weight_f < 0.0f)
      {
        weight_f = 0.0f;
      }
      if (weight_f < ratio_f)
      {
        factor_f = GenMulF(frame.slot_d4, ((const float *) (void *) GT_LOAD_P(u32, frame.slot_5c))[0xf]);
        weight_f = GenMulF(frame.slot_d0, ((const float *) (void *) GT_LOAD_P(u32, frame.slot_5c))[0x10]);
        if (frame.slot_68 == 0)
        {
          aux_ptr = (void *) gen_str_0049da20;
        }
        else
        {
          aux_ptr = (void *) gen_str_0049da2c;
        }
        FUN_0010df48(frame.slot_64, (void *) (((u8 *) object_ptr) + 0x30), aux_ptr);
        if (weight_f <= factor_f)
        {
          weight_f = factor_f;
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, object_ptr->ptr_30);
        if ((0.0f < weight_f) && (record_ptr != 0))
        {
          GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(weight_f, record_ptr, 0, 0, 0);
          GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_44)(1.0f, record_ptr, 0, 0, 0);
          GT_LOAD_FN(Vcall_00110268_8, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_28)(record_ptr, 1);
          GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
          GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, object_ptr->ptr_30);
      }
      else
      {
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, object_ptr->ptr_30);
      }
      if (record_ptr == 0)
      {
        object_ptr->f32_38 = ratio_f;
      }
      else
      {
        GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, &frame.slot_140);
        object_ptr->f32_38 = ratio_f;
      }
      GT_STORE_P(frame.slot_80 , (void *) (&frame.slot_128));
      frame.slot_7c = 0;
      GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr, item_ptr->ptr_0)->ptr_40)(item_ptr, &frame.slot_158);
      frame.slot_50 = 0;
      slot_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00110268_11, GT_LOAD_P(Vtable_00110268_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr));
      frame.slot_f8 = gen_data_004d9934;
      frame.slot_110[2] = GenSqrtF(GenAddF(GenMulF(frame.slot_158, frame.slot_158), GenMulF(frame.slot_154, frame.slot_154)));
      entry_ptr = (void *) (gen_arru8_004e6190 + (((s32) ((__INTPTR_TYPE__) slot_ptr)) * 0x798));
      frame.slot_110[3] = frame.slot_158;
      frame.slot_f4 = (float) gen_f32_004d9938;
      frame.slot_110[1] = frame.slot_150;
      frame.slot_100 = frame.slot_154;
      frame.slot_110[0] = frame.slot_58;
      frame.slot_fc = GenAbsF(frame.slot_14c);
      GT_STORE_P(frame.slot_78 , (void *) entry_ptr);
      frame.slot_f8 = gt_fpu_bits(GT_LOAD_FN(Vcall_00110268_2_f, GT_LOAD_P(Vtable_00110268_ptr, item_ptr->ptr_0)->ptr_34)(item_ptr, (void *) gen_arru8_004e6190));
      frame.slot_f4 = (float) GT_LOAD_FN(Vcall_00110268_9, GT_LOAD_P(Vtable_00110268_ptr, item_ptr->ptr_0)->ptr_38)(item_ptr);
      GT_STORE_P(frame.slot_120 , (void *) (((u8 *) object_ptr) + 0x10));
      GT_STORE_P(frame.slot_118 , (void *) (((u8 *) object_ptr) + 0x20));
      frame.slot_114 = gen_data_004d9918;
      context_ptr = (void *) entry_ptr;
      GT_STORE_P(frame.slot_128 , (void *) object_ptr);
      frame.slot_124 = value_f;
      frame.slot_11c = value_f;
      do
      {
        kind = (u32) ((u8) context_ptr->u8_281);
        ratio_f = 0.0f;
        if (kind == 0)
        {
          factor_f = 1.0f;
          value_f = 0.0f;
        }
        else
        {
          factor_f = 1.0f;
          value_f = 0.0f;
          weight_f = 0.0f;
          do
          {
            offset = (GenClz((u32) ((__UINTPTR_TYPE__) kind)) - 0x18U) & 0xff;
            owner_ptr = (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr5, frame.slot_78)) + (offset * 0x4c)) + frame.slot_50 + 0x20);
            flag = ((u8) (1 << ((7 - offset) & 0x1f))) ^ ((u8) kind);
            delta_f = (float) FUN_0010c9a0(*(float *) ((u8 *) &frame + offsetof(Frame_00110268, slot_110) + (u32) (u8) owner_ptr->u8_48 * 4), owner_ptr);
            status = owner_ptr->u8_49;
            kind = (u32) flag;
            if (status == 2)
            {
              value_f = GenMulF(value_f, delta_f);
            }
            else
              if (status < 3)
            {
              if (status == 1)
              {
                value_f = GenAddF(value_f, delta_f);
              }
            }
            else
              if (status == 3)
            {
              factor_f = GenMulF(factor_f, delta_f);
            }
            else
              if (status == 4)
            {
              if (ratio_f != weight_f)
              {
                delta_f = GenMulF(delta_f, ratio_f);
              }
              ratio_f = delta_f;
            }
          }
          while (flag != 0);
        }
        record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, frame.slot_80)->voidptr_0);
        slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_tmp5, entry_ptr->ptr_14);
        if ((record_ptr->s32_0 == entry_ptr->s32_10) && (GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_tmp5, record_ptr->ptr_4) == slot_ptr))
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8);
          label_13:
          if (item_ptr != 0)
          {
            delta_f = entry_ptr->f32_1c;
            weight_f = ((const float *) (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, frame.slot_80))[1];
            GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr, item_ptr->ptr_0)->ptr_48)(GenMulF(GenMulF(((const float *) (void *) gen_arru8_004e5fa8)[frame.slot_48 + ((u32) ((u8) entry_ptr->u8_280))], GenSqrtF(value_f)), entry_ptr->f32_18), item_ptr, 0, (void *) gen_arru8_004e5fa8, 0);
            GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, ((LocalView_p2r9s_b04_00_00110268_ptr4 *) item_ptr)->ptr_0)->ptr_44)(GenMulF(GenMulF(delta_f, factor_f), weight_f), item_ptr, 0, 0, 0);
            GT_LOAD_FN(Vcall_00110268_5, GT_LOAD_P(Vtable_00110268_obj2, ((LocalView_p2r9s_b04_00_00110268_obj2 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8))->ptr_0)->ptr_4c)(ratio_f, (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8), 0);
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8);
            if (record_ptr != 0)
            {
              GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_30)(record_ptr, &frame.slot_140);
              GT_LOAD_FN(Vcall_00110268_1, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_34)(record_ptr, frame.slot_74);
              GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_50)(record_ptr);
            }
          }

        }
        else
        {
          record_ptr->s32_0 = entry_ptr->s32_10;
          GT_STORE_P(record_ptr->ptr_4 , (void *) slot_ptr);
          if (((u8 *) entry_ptr)[frame.slot_7c] == '\0')
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8);
            goto label_13;
          }
          if ((entry_ptr->u8_f & 1) == 0)
          {
            FUN_0010df48(frame.slot_64, (void *) (((u8 *) record_ptr) + 8), entry_ptr);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8);
            goto label_13;
          }
          slot_ptr = (void *) FUN_002b7924(entry_ptr);
          if (slot_ptr == 0)
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8);
            goto label_13;
          }
          FUN_0010dd88(frame.slot_64, (void *) (((u8 *) record_ptr) + 8));
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8);
          if (item_ptr != 0)
          {
            GT_LOAD_FN(Vcall_00110268_10, GT_LOAD_P(Vtable_00110268_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr, 0, 0, slot_ptr->u32_4);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr, record_ptr->ptr_8);
            goto label_13;
          }
        }
        frame.slot_7c = frame.slot_7c + 1;
        entry_ptr = (void *) (((u8 *) entry_ptr) + 0x288);
        context_ptr = (void *) (((u8 *) context_ptr) + 0x288);
        frame.slot_50 = frame.slot_50 + 0x288;
        GT_STORE_P(frame.slot_80 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, frame.slot_80)) + 8));
      }
      while (frame.slot_7c != 3);
      object_ptr = (void *) (((u8 *) object_ptr) + 0x40);
      frame.slot_4c = frame.slot_4c + 0xc;
      frame.slot_70 = frame.slot_70 + 1;
    }
    while (frame.slot_70 != 4);
    mode = value->u8_2d;
    frame.slot_70 = 4;
  }
  else
  {
    object_ptr = 0;
    if (value->s8_2e != mode)
    {
      slot_ptr = (void *) (((Arg0Object_5ff296 *) ((void *) value + 0x800)));
      do
      {
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, slot_ptr->ptr_30);
        object_ptr = (void *) (((u8 *) object_ptr) + 1);
        slot_ptr->u32_38 = 0;
        if (record_ptr != 0)
        {
          GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
          GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, slot_ptr->ptr_8);
        if (record_ptr != 0)
        {
          GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
          GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, slot_ptr->ptr_18);
        if (record_ptr != 0)
        {
          GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
          GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00110268_ptr4, slot_ptr->ptr_28);
        slot_ptr = (void *) (((u8 *) slot_ptr) + 0x40);
        if (record_ptr != 0)
        {
          GT_LOAD_FN(Vcall_00110268_6, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_48)(0, record_ptr, 0, 0, 0);
          GT_LOAD_FN(Vcall_00110268_7, GT_LOAD_P(Vtable_00110268_ptr4, record_ptr->ptr_0)->ptr_54)(record_ptr);
        }
      }
      while (object_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
      mode = value->u8_2d;
    }
  }
  value->s8_2e = mode;
  label_12:
  FUN_0033057c(value);

  return;
}
