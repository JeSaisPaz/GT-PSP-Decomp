/* GT PSP EBOOT 0x0004cc74 - leaf helper */
#include "p3_alclean_00.h"
u32 fn_str_mcarparameter_0004cc74(s32 *object, u32 value2, s32 value3, Arg3Object_8ce481 *object4)
{
  Frame_0004cc74 frame;
  s16 word;
  u8 value;
  s32 state;
  void *aux_ptr;
  u32 *temp_ptr;
  LocalView_p3_alclean_00_0004cc74_ptr2 *object_ptr;
  float *call_ptr;
  s16 *data_ptr;
  u32 offset;
  LocalView_p3_alclean_00_0004cc74_ptr4 *item_ptr;
  u8 *work_ptr;
  u32 *state_ptr;
  u32 status;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  value = 1;
  if (0 < value3)
  {
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0004cc74_ptr4, object4->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00499394);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(Vcall_0004cc74_1, GT_LOAD_P(Vtable_0004cc74_ptr4, item_ptr->ptr_0)->ptr_3c)(item_ptr);
    value = state != 0;
  }
  rate_f = 1000.0f;
  if (1 < value3)
  {
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0004cc74_ptr4, object4->ptr_4);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00499394);
      state = 0;
    }
    else
    {
      (void) state;
    }
    rate_f = (float) GT_LOAD_FN(Vcall_0004cc74_2, GT_LOAD_P(Vtable_0004cc74_ptr4, item_ptr->ptr_0)->ptr_54)(item_ptr);
  }
  time_f = 200.0f;
  if (2 < value3)
  {
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0004cc74_ptr4, object4->ptr_8);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00499394);
      state = 0;
    }
    else
    {
      (void) state;
    }
    time_f = (float) GT_LOAD_FN(Vcall_0004cc74_2, GT_LOAD_P(Vtable_0004cc74_ptr4, item_ptr->ptr_0)->ptr_54)(item_ptr);
  }
  delta_f = 1.0f;
  if (3 < value3)
  {
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0004cc74_ptr4, object4->ptr_c);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00499394);
      state = 0;
    }
    else
    {
      (void) state;
    }
    delta_f = (float) GT_LOAD_FN(Vcall_0004cc74_2, GT_LOAD_P(Vtable_0004cc74_ptr4, item_ptr->ptr_0)->ptr_54)(item_ptr);
    if (delta_f != 0.0f)
    {
      delta_f = GenDivF(1.0f, delta_f);
    }
  }
  weight_f = 1.0f;
  if (4 < value3)
  {
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0004cc74_ptr4, object4->ptr_10);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00499394);
      state = 0;
    }
    else
    {
      (void) state;
    }
    weight_f = (float) GT_LOAD_FN(Vcall_0004cc74_2, GT_LOAD_P(Vtable_0004cc74_ptr4, item_ptr->ptr_0)->ptr_54)(item_ptr);
    if (weight_f != 0.0f)
    {
      weight_f = GenDivF(1.0f, weight_f);
    }
  }
  FUN_70d5_000507c4(&frame.slot_140, value2);
  if (frame.slot_140 == 0)
  {
    FUN_00257b7c(gen_str_004993bc);
  }
  aux_ptr = FUN_7699_00050678(frame.slot_140);
  FUN_4202_002579ec(&frame.slot_140);
  FUN_000a1af4(aux_ptr, &frame.slot_138);
  FUN_00294c1c(&frame.slot_13c, 8);
  status = (u32) frame.slot_12a;
  temp_ptr = FUN_003275e0(0x804);
  *temp_ptr = status;
  factor_f = frame.slot_138;
  if ((!value) && (frame.slot_138 <= rate_f))
  {
    factor_f = rate_f;
  }
  rate_f = 0.0f;
  if (status != 0)
  {
    ratio_f = 0.0f;
    offset = 0;
    data_ptr = frame.slot_128;
    call_ptr = frame.slot_f8;
    object_ptr = (void *) temp_ptr;
    do
    {
      word = *data_ptr;
      offset = offset + 1;
      data_ptr = (s16 *) (((u8 *) data_ptr) + 2);
      scale_f = GenDivF((float) (((s32) word) - ((s32) frame.slot_128[0])), gt_fpu_cvt_s_w((s32) (((u32) frame.slot_12c) - ((s32) frame.slot_128[0]))));
      object_ptr->u32_4 = gt_fpu_bits(scale_f);
      value_f = *call_ptr;
      call_ptr = (float *) (((u8 *) call_ptr) + 4);
      value_f = GenDivF(value_f, GenMulF(delta_f, factor_f));
      object_ptr->u32_8 = gt_fpu_bits(value_f);
      object_ptr = (void *) (&object_ptr->u32_8);
      if (ratio_f < value_f)
      {
        ratio_f = value_f;
        rate_f = scale_f;
      }
    }
    while (status != offset);
  }
  state_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c)->voidptr_14);
  FUN_00240d9c(&frame.slot_144, temp_ptr, 0x804, 1);
  if (state_ptr != (&frame.slot_144))
  {
    FUN_70d5_00257ad8(state_ptr, frame.slot_144);
  }
  FUN_002579ec(&frame.slot_144);
  temp_ptr = FUN_003275e0(0x804);
  *temp_ptr = status;
  delta_f = frame.slot_134;
  if ((!value) && (frame.slot_134 <= time_f))
  {
    delta_f = time_f;
  }
  time_f = 0.0f;
  if (status != 0)
  {
    factor_f = 0.0f;
    offset = 0;
    data_ptr = frame.slot_128;
    call_ptr = frame.slot_98;
    object_ptr = (void *) temp_ptr;
    do
    {
      word = *data_ptr;
      offset = offset + 1;
      data_ptr = (s16 *) (((u8 *) data_ptr) + 2);
      value_f = GenDivF((float) (((s32) word) - ((s32) frame.slot_128[0])), gt_fpu_cvt_s_w((s32) (((u32) frame.slot_12c) - ((s32) frame.slot_128[0]))));
      object_ptr->u32_4 = gt_fpu_bits(value_f);
      ratio_f = *call_ptr;
      call_ptr = (float *) (((u8 *) call_ptr) + 4);
      ratio_f = GenDivF(ratio_f, GenMulF(weight_f, delta_f));
      object_ptr->u32_8 = gt_fpu_bits(ratio_f);
      object_ptr = (void *) (&object_ptr->u32_8);
      if (factor_f < ratio_f)
      {
        factor_f = ratio_f;
        time_f = value_f;
      }
    }
    while (status != offset);
  }
  state_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c)->voidptr_14)) + 4);
  FUN_00240d9c(&frame.slot_148, temp_ptr, 0x804, 1);
  if (state_ptr != (&frame.slot_148))
  {
    FUN_70d5_00257ad8(state_ptr, frame.slot_148);
  }
  FUN_002579ec(&frame.slot_148);
  state_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c)->voidptr_14)) + 8);
  FUN_00283eec(&frame.slot_14c, frame.slot_138);
  if (state_ptr != (&frame.slot_14c))
  {
    FUN_70d5_00257ad8(state_ptr, frame.slot_14c);
  }
  FUN_002579ec(&frame.slot_14c);
  state_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c)->voidptr_14)) + 0xc);
  FUN_00283eec(&frame.slot_150, frame.slot_134);
  if (state_ptr != (&frame.slot_150))
  {
    FUN_70d5_00257ad8(state_ptr, frame.slot_150);
  }
  FUN_002579ec(&frame.slot_150);
  delta_f = 0.0f;
  state_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c)->voidptr_14)) + 0x10);
  if (status != 0)
  {
    delta_f = gt_fpu_cvt_s_w((s32) frame.slot_128[0]);
  }
  FUN_00283eec(&frame.slot_154, delta_f);
  if (state_ptr != (&frame.slot_154))
  {
    FUN_70d5_00257ad8(state_ptr, frame.slot_154);
  }
  FUN_002579ec(&frame.slot_154);
  state_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c)->voidptr_14)) + 0x14);
  FUN_00283eec(&frame.slot_158, (float) frame.slot_12c);
  if (state_ptr != (&frame.slot_158))
  {
    FUN_70d5_00257ad8(state_ptr, frame.slot_158);
  }
  FUN_002579ec(&frame.slot_158);
  state_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c)->voidptr_14)) + 0x18);
  FUN_00283eec(&frame.slot_15c, rate_f);
  if (state_ptr != (&frame.slot_15c))
  {
    FUN_70d5_00257ad8(state_ptr, frame.slot_15c);
  }
  FUN_002579ec(&frame.slot_15c);
  work_ptr = ((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c)->voidptr_14)) + 0x1c;
  FUN_00283eec(&frame.slot_160, time_f);
  if (((void *) work_ptr) != (&frame.slot_160))
  {
    FUN_70d5_00257ad8(work_ptr, frame.slot_160);
  }
  FUN_002579ec(&frame.slot_160);
  if (((void *) object) != (&frame.slot_13c))
  {
    FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0004cc74_1, frame.slot_13c));
  }
  return FUN_002579ec(&frame.slot_13c);
}
