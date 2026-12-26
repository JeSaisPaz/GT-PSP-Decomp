/* GT PSP EBOOT 0x00166d58 - leaf helper */
#include "b05_ui_r2_00.h"
void fn_str_mtransform_00166d58(Arg0Object_98e18c *value)
{
  Frame_00166d58 frame;
  u8 word;
  u8 data_word;
  u8 field_value;
  s32 state;
  s32 *aux_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  aux_ptr = &value->s32_a0;
  value->u32_e0 = value->u32_e0 & 0xffefffff;
  if (value->s32_a0 != 0)
  {
    FUN_00179738(value->s32_a0);
  }
  ratio_f = value->f32_bc;
  scale_f = value->f32_c0;
  delta_f = value->f32_b4;
  rate_f = value->f32_b8;
  time_f = value->f32_ac;
  factor_f = value->f32_b0;
  weight_f = value->f32_c4;
  if ((1.1920929e-07f <= GenAbsF(ratio_f)) || ((data_word = 0, 1.1920929e-07f <= GenAbsF(scale_f))))
  {
    data_word = 1;
  }
  word = 1;
  if ((GenAbsF(GenSubF(delta_f, 1.0f)) < 1.1920929e-07f) && ((word = 0, 1.1920929e-07f <= GenAbsF(GenSubF(rate_f, 1.0f)))))
  {
    word = 1;
  }
  value_f = GenAbsF(factor_f);
  field_value = 1;
  if ((((GenAbsF(weight_f) < 1.1920929e-07f) && (!word)) && (GenAbsF(time_f) < 1.1920929e-07f)) && ((field_value = 0, 1.1920929e-07f <= value_f)))
  {
    field_value = 1;
  }
  if (data_word)
  {
    state = *aux_ptr;
  }
  else
  {
    if (!field_value)
    {
      return;
    }
    state = *aux_ptr;
  }
  if (state == 0)
  {
    FUN_00179fbc(&frame.slot_60);
    if (aux_ptr != (&frame.slot_60))
    {
      FUN_00257ad8(aux_ptr, frame.slot_60);
    }
    FUN_4202_002579ec(&frame.slot_60);
  }
  if (data_word)
  {
    state = value->s32_a0;
    if (state == 0)
    {
      FUN_c667_00257b7c(gen_str_0049e8b4);
    }
    FUN_001797f4(ratio_f, scale_f, state);
  }
  if (field_value)
  {
    FUN_b940_0016635c(value, 0, 0, &frame.slot_5c, frame.slot_58);
    state = value->s32_a0;
    scale_f = GenMulF(value->f32_a4, frame.slot_5c);
    ratio_f = GenMulF(value->f32_a8, frame.slot_58[0]);
    if (state == 0)
    {
      FUN_00257b7c(gen_str_0049e8b4);
    }
    FUN_001797f4(scale_f, ratio_f, state);
    if (GenAbsF(weight_f) >= 1.1920929e-07f)
    {
      state = value->s32_a0;
      if (state == 0)
      {
        FUN_c667_00257b7c(gen_str_0049e8b4);
      }
      FUN_001797fc(weight_f, state);
    }
    if (word)
    {
      state = *aux_ptr;
      if (state == 0)
      {
        FUN_c667_00257b7c(gen_str_0049e8b4);
      }
      FUN_00179704(delta_f, rate_f, state);
    }
    if (1.1920929e-07f <= value_f)
    {
      state = *aux_ptr;
      if (state == 0)
      {
        FUN_c667_00257b7c(gen_str_0049e8b4);
      }
      FUN_0017980c(factor_f, state);
    }
    state = *aux_ptr;
    if (GenAbsF(time_f) >= 1.1920929e-07f)
    {
      if (state == 0)
      {
        FUN_c667_00257b7c(gen_str_0049e8b4);
      }
      FUN_00179804(time_f, state);
      state = *aux_ptr;
    }
    delta_f = GenNegF(scale_f);
    if (state == 0)
    {
      FUN_c667_00257b7c(gen_str_0049e8b4);
      delta_f = GenNegF(scale_f);
    }
    FUN_5507_001797f4(delta_f, GenNegF(ratio_f), state);
  }
  return;
}
