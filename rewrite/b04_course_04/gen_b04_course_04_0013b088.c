/* GT PSP EBOOT 0x0013b088 - leaf helper */
#include "b04_course_04.h"
float gen_b04_course_04_0013b088(Arg0Object_317892 *value)
{
  u8 word;
  u8 data_word;
  u8 field_value;
  u8 raw_word;
  u8 bits;
  u8 code_word;
  u8 token;
  u8 payload;
  u8 raw_value;
  u8 cell;
  u8 slot_value;
  LocalView_b04_course_04_0013b088_tmp *object_ptr;
  s8 state;
  u32 status;
  LocalView_b04_course_04_0013b088_tmp3 *item_ptr;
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
  object_ptr = GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c);
  item_ptr = GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp3, value->ptr_8);
  value_f = (float) FUN_0015149c(value);
  data_word = item_ptr->f32_5ec == 0.0f;
  range_f = GenMulF((float) GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c)->u16_23e, 0.10471976f);
  status = (u32) item_ptr->u8_5f8;
  offset_f = GenMulF(*((float *) (((u8 *) (((void *) item_ptr) + (((u32) object_ptr->u8_272) * 4))) + 0x5fc)), *((float *) (((u8 *) (((void *) object_ptr) + (status * 4))) + 0x2c8)));
  if (status == 0)
  {
    offset_f = GenNegF(offset_f);
  }
  token = 0;
  if (data_word)
  {
    if (0.8f < item_ptr->f32_538)
    {
      token = 1;
      if (item_ptr->f32_530 <= 0.0f)
      {
        token = 0;
      }
      goto label_1;
    }
    scale_f = item_ptr->f32_77c;
  }
  else
  {
    label_1:
    scale_f = item_ptr->f32_77c;

  }
  state = item_ptr->s8_781;
  scale_f = GenAddF(GenMulF(scale_f, 8.0f), 0.5f);
  if (state == '\x01')
  {
    if (6.8f <= scale_f)
    {
      item_ptr->u8_781 = 0;
      state = '\0';
      status = (u32) item_ptr->u8_5f8;
    }
    else
      if (scale_f < 1.5f)
    {
      state = '\x02';
      item_ptr->u8_781 = 2;
      status = (u32) item_ptr->u8_5f8;
    }
  }
  else
    if (state == '\0')
  {
    if (scale_f < 6.2f)
    {
      item_ptr->u8_781 = 1;
      state = '\x01';
      status = (u32) item_ptr->u8_5f8;
    }
  }
  else
    if ((state == '\x02') && (2.5f <= scale_f))
  {
    state = '\x01';
    item_ptr->u8_781 = 1;
    status = (u32) item_ptr->u8_5f8;
  }
  word = state != '\x02';
  if (object_ptr->s8_282 == '\x03')
  {
    scale_f = item_ptr->f32_6c4;
    bits = 1;
    if (scale_f < 0.02777778f)
    {
      bits = 0;
    }
  }
  else
  {
    scale_f = item_ptr->f32_6c4;
    bits = 0;
  }
  output_f = 0.0f;
  if (status == 0)
  {
    code_word = 0;
    gain_f = 0.0f;
  }
  else
  {
    code_word = 0;
    gain_f = 0.0f;
    if (bits)
    {
      output_f = item_ptr->f32_534;
      if (0.1f <= output_f)
      {
        scale_f = (float) FUN_001428c0(scale_f, gen_arrs16_004d9f9c);
        output_f = GenDivF(GenMulF(scale_f, GenSubF(output_f, 0.1f)), 0.9f);
      }
      else
      {
        scale_f = (float) FUN_001428c0(scale_f, gen_arrs16_004d9f48);
        output_f = GenDivF(GenMulF(scale_f, GenSubF(output_f, 0.1f)), -0.1f);
      }
      if (output_f <= 0.0f)
      {
        gain_f = 0.0f;
        status = (u32) item_ptr->u8_5f8;
        scale_f = item_ptr->f32_6c4;
        code_word = 1;
      }
      else
      {
        scale_f = item_ptr->f32_6c4;
        if (output_f <= GenMulF(GenMulF(item_ptr->f32_57c, GenDivF(GenMulF(item_ptr->f32_590, 60.0f), 6.2831855f)), 0.00010479058f))
        {
          status = (u32) item_ptr->u8_5f8;
          code_word = 1;
          gain_f = output_f;
        }
        else
        {
          gain_f = GenSubF(output_f, 0.0f);
          if ((0.0f <= scale_f) && ((gain_f = GenSubF(output_f, 25.0f), scale_f < 5.555556f)))
          {
            gain_f = GenSubF(output_f, GenMulF(scale_f, 4.5f));
          }
          status = (u32) item_ptr->u8_5f8;
          if (gain_f < 0.0f)
          {
            code_word = 1;
            gain_f = 0.0f;
          }
          else
          {
            code_word = 1;
          }
        }
      }
    }
  }
  limit_f = item_ptr->f32_534;
  ratio_f = scale_f;
  if (status == 0)
  {
    ratio_f = GenNegF(scale_f);
  }
  time_f = limit_f;
  if (4.166667f < ratio_f)
  {
    time_f = 0.0f;
    ratio_f = GenDivF(GenSubF(4.166667f, ratio_f), 4.166667f);
    if ((ratio_f <= 0.0f) && ((time_f = -0.8f, (-1.0f) <= ratio_f)))
    {
      time_f = GenMulF(ratio_f, 0.8f);
    }
    time_f = GenAddF(time_f, GenMulF(limit_f, GenSubF(1.0f, time_f)));
  }
  if ((item_ptr->f32_538 <= 0.0f) || data_word)
  {
    ratio_f = time_f;
    if (offset_f < 0.0f)
    {
      ratio_f = GenMulF(GenAddF(GenDivF(offset_f, 209.43951f), 1.0f), 4.0f);
      if (1.0f < ratio_f)
      {
        ratio_f = 1.0f;
      }
      else
        if (ratio_f < 0.0f)
      {
        ratio_f = 0.0f;
      }
      ratio_f = GenMulF(time_f, ratio_f);
    }
    label_2:
    if (ratio_f < 0.0f)
      goto label_3;

    label_4:
    factor_f = (float) FUN_0013acc4(offset_f, value);

    factor_f = GenMulF(factor_f, ratio_f);
  }
  else
  {
    ratio_f = offset_f;
    if (offset_f < 0.0f)
    {
      ratio_f = GenNegF(offset_f);
    }
    ratio_f = GenMulF(ratio_f, 0.023873242f);
    if (1.0f < ratio_f)
    {
      ratio_f = 1.0f;
    }
    ratio_f = GenMulF(GenMulF(ratio_f, item_ptr->f32_538), -4.0f);
    if ((-1.0f) <= ratio_f)
      goto label_2;
    ratio_f = -1.0f;
    label_3:
    if ((0.10471976f <= offset_f) || ((factor_f = 0.0f, offset_f <= (-0.10471976f))))
      goto label_4;

  }
  if (token)
  {
    factor_f = 0.0f;
  }
  if (item_ptr->s8_d != '\0')
  {
    factor_f = 0.0f;
  }
  if (code_word)
  {
    factor_f = 0.0f;
  }
  amount_f = GenDivF(GenMulF(offset_f, 60.0f), 6.2831855f);
  ratio_f = GenMulF(GenMulF(factor_f, amount_f), 0.00010479058f);
  if (offset_f < 0.0f)
  {
    ratio_f = GenNegF(ratio_f);
  }
  if (token)
  {
    bits = 0;
  }
  else
  {
    bits = 1;
    if (factor_f <= 0.0f)
    {
      bits = 0;
    }
  }
  if (factor_f < 0.0f)
  {
    cell = 1;
    if (data_word)
    {
      cell = 0;
    }
  }
  else
  {
    cell = 0;
  }
  object_ptr = GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c);
  level_f = 523.5988f;
  if ((object_ptr->s8_282 != '\x03') && ((level_f = 471.23892f, object_ptr->s8_282 != '\x02')))
  {
    level_f = 418.87903f;
  }
  if (status != 1)
  {
    limit_f = 0.0f;
  }
  payload = 1;
  delta_f = level_f;
  if (!token)
  {
    payload = 0;
    delta_f = 0.0f;
    if (0.0f <= scale_f)
    {
      if (scale_f < 19.444445f)
      {
        if (code_word)
          goto label_5;
        if (10.0f <= ratio_f)
        {
          delta_f = GenMulF(level_f, limit_f);
        }
      }
      else
      {
        delta_f = GenMulF(level_f, limit_f);
        if (code_word)
        {
          label_5:
          delta_f = (float) FUN_001428c0(gain_f, gen_arrs16_004d9f3c);

          if (level_f < delta_f)
          {
            object_ptr = GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c);
            scale_f = item_ptr->f32_6c4;
            payload = 0;
            delta_f = level_f;
          }
          else
          {
            object_ptr = GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c);
            scale_f = item_ptr->f32_6c4;
            payload = 0;
          }
        }
        else
        {
          payload = 0;
        }
      }
    }
  }
  gain_f = 0.0f;
  if ((scale_f < 19.444445f) || (104.71976f <= delta_f))
  {
    scale_f = -104.71976f;
  }
  else
    if (state != '\0')
  {
    gain_f = 104.71976f;
    delta_f = 104.71976f;
    scale_f = -104.71976f;
    payload = 1;
  }
  else
  {
    scale_f = 105.76695f;
    delta_f = 104.71976f;
  }
  if (delta_f < range_f)
  {
    if (word)
    {
      delta_f = 0.0f;
      if (item_ptr->f32_530 == 0.0f)
      {
        scale_f = 105.76695f;
      }
      limit_f = item_ptr->f32_590;
    }
    else
    {
      limit_f = item_ptr->f32_590;
    }
  }
  else
  {
    limit_f = item_ptr->f32_590;
  }
  field_value = limit_f < scale_f;
  scale_f = delta_f;
  if (state != '\0')
  {
    if (token)
    {
      delta_f = GenSubF(delta_f, offset_f);
    }
    else
    {
      gain_f = 209.43951f;
      if (word)
      {
        gain_f = 104.71976f;
      }
      if (delta_f < range_f)
      {
        payload = 1;
      }
      scale_f = GenAddF(gain_f, delta_f);
      if (level_f < scale_f)
      {
        if (word)
        {
          gain_f = GenSubF(level_f, delta_f);
        }
        scale_f = level_f;
      }
      field_value = 0;
      delta_f = GenSubF(scale_f, offset_f);
    }
  }
  else
  {
    delta_f = GenSubF(delta_f, offset_f);
  }
  rate_f = item_ptr->f32_778;
  weight_f = -1047.1976f;
  level_f = 1047.1976f;
  delta_f = GenAddF(scale_f, GenMulF(delta_f, 2.5f));
  if (object_ptr->s8_282 != '\x03')
  {
    weight_f = -680.6784f;
    level_f = 680.6784f;
  }
  if (level_f < delta_f)
  {
    label_6:
    scale_f = GenAddF(offset_f, GenDivF(GenSubF(level_f, offset_f), 3.5f));

    delta_f = level_f;
    if (scale_f < range_f)
    {
      scale_f = 0.0f;
    }
  }
  else
    if (delta_f < weight_f)
  {
    level_f = weight_f;
    goto label_6;
  }
  if (limit_f < range_f)
  {
    level_f = 5235.988f;
    if (scale_f < range_f)
      goto label_7;
  }
  else
  {
    level_f = 0.0f;
    if (limit_f <= range_f)
    {
      label_7:
      level_f = 5235.988f;

      if (scale_f != 0.0f)
      {
        level_f = 0.0f;
      }
    }
  }
  if (rate_f < delta_f)
  {
    limit_f = GenMulF(level_f, value_f);
    if (level_f == 0.0f)
    {
      limit_f = GenMulF(value_f, 1047.1976f);
    }
    rate_f = GenAddF(rate_f, limit_f);
    if (rate_f <= delta_f)
    {
      limit_f = GenSubF(rate_f, offset_f);
    }
    else
    {
      label_8:
      limit_f = GenSubF(delta_f, offset_f);

      rate_f = delta_f;
    }
  }
  else
    if (delta_f < rate_f)
  {
    limit_f = GenMulF(level_f, value_f);
    if (level_f == 0.0f)
    {
      limit_f = GenMulF(value_f, 523.5988f);
    }
    rate_f = GenSubF(rate_f, limit_f);
    limit_f = GenSubF(rate_f, offset_f);
    if (rate_f < delta_f)
      goto label_8;
  }
  else
  {
    limit_f = GenSubF(rate_f, offset_f);
  }
  item_ptr->f32_778 = rate_f;
  raw_value = 1;
  limit_f = GenAddF(offset_f, GenDivF(limit_f, 3.5f));
  item_ptr->f32_590 = limit_f;
  if (limit_f < range_f)
  {
    raw_value = 0;
    label_9:
    scale_f = 0.0f;

    limit_f = item_ptr->f32_590;
    range_f = 0.0f;
  }
  else
  {
    if (field_value)
      goto label_9;
    range_f = 1.0f;
    if ((!code_word) && ((range_f = GenAddF(GenDivF(scale_f, 418.87903f), 0.0f), 1.0f < range_f)))
    {
      range_f = 1.0f;
    }
    scale_f = (float) FUN_001451a0(range_f, value);
    if ((!code_word) && (GenMulF(time_f, scale_f) < 0.0f))
    {
      scale_f = 0.0f;
    }
    limit_f = item_ptr->f32_590;
    range_f = GenMulF(GenMulF(scale_f, GenDivF(GenMulF(limit_f, 60.0f), 6.2831855f)), 0.00010479058f);
  }
  if (code_word)
  {
    ratio_f = GenSubF(output_f, range_f);
  }
  time_f = 0.0f;
  if ((GenMulF((float) GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c)->u16_23e, 0.10471976f) <= GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp3, value->ptr_8)->f32_590) && (0.0f < range_f))
  {
    limit_f = GenDivF(GenMulF(limit_f, 60.0f), 6.2831855f);
    if (GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c)->s8_282 == '\x01')
    {
      time_f = (float) FUN_001428c0(limit_f, gen_arrs16_004da010);
      time_f = GenMulF(range_f, time_f);
    }
    else
    {
      time_f = (float) FUN_001428c0(limit_f, gen_arrs16_004d9fcc);
      time_f = GenMulF(range_f, time_f);
    }
  }
  limit_f = 0.0f;
  level_f = 0.0f;
  item_ptr->f32_5c4 = GenAddF(item_ptr->f32_5c4, GenMulF(time_f, value_f));
  time_f = scale_f;
  if (0.0f < range_f)
  {
    if (payload)
    {
      time_f = 0.0f;
      if (!code_word)
        goto label_10;
      gain_f = 0.0f;
      level_f = range_f;
      scale_f = time_f;
    }
    else
    {
      if (!code_word)
      {
        gain_f = GenDivF(GenMulF(gain_f, scale_f), item_ptr->f32_590);
        if (scale_f < gain_f)
        {
          gain_f = scale_f;
        }
        else
          if (gain_f < 0.0f)
        {
          gain_f = 0.0f;
        }
        time_f = GenSubF(scale_f, gain_f);
        scale_f = GenAddF(gain_f, GenDivF(time_f, 3.5f));
        label_10:
        level_f = 0.0f;

        limit_f = scale_f;
        if (0.0f < scale_f)
        {
          level_f = GenMulF(GenMulF(GenDivF(GenMulF(item_ptr->f32_590, 60.0f), 6.2831855f), scale_f), 0.00010479058f);
        }
        goto label_11;
      }
      level_f = GenDivF(GenMulF(gain_f, range_f), item_ptr->f32_590);
      if (range_f < level_f)
      {
        level_f = range_f;
      }
      else
        if (level_f < 0.0f)
      {
        level_f = 0.0f;
      }
      gain_f = GenSubF(range_f, level_f);
    }
    ratio_f = GenAddF(ratio_f, level_f);
    limit_f = 0.0f;
    range_f = gain_f;
    time_f = scale_f;
  }
  label_11:
  if ((!raw_value) || payload)
  {
    if (code_word)
      goto label_12;
    label_13:
    raw_word = 0;

    if (0.0f < limit_f)
    {
      raw_word = 1;
    }
  }
  else
  {
    if (!code_word)
    {
      time_f = GenDivF(GenMulF(time_f, 2.5f), 3.5f);
      goto label_13;
    }
    time_f = 0.0f;
    if (100.0f <= amount_f)
    {
      time_f = GenDivF(range_f, GenMulF(amount_f, 0.00010479058f));
    }
    label_12:
    raw_word = 0.0f < level_f;

    if ((0.0f < output_f) && (0.0f < range_f))
    {
      raw_word = 1;
    }
  }

  if ((!word) && (level_f < ratio_f))
  {
    ratio_f = GenDivF(level_f, ratio_f);
    if (ratio_f < 0.0f)
    {
      ratio_f = GenNegF(ratio_f);
    }
    factor_f = GenMulF(factor_f, ratio_f);
    ratio_f = level_f;
  }
  if (code_word)
  {
    factor_f = (float) FUN_0013acc4(offset_f, value);
    offset_f = GenMulF(amount_f, 0.00010479058f);
    range_f = GenMulF(factor_f, offset_f);
    if (range_f < 0.0f)
    {
      range_f = GenNegF(range_f);
    }
    if (range_f < ratio_f)
    {
      ratio_f = range_f;
    }
    else
      if (ratio_f < GenNegF(range_f))
    {
      ratio_f = GenNegF(range_f);
      factor_f = GenNegF(factor_f);
    }
    else
      if ((-0.10471976f) < amount_f)
    {
      if (amount_f < 0.10471976f)
      {
        if (ratio_f < 0.0f)
        {
          factor_f = GenNegF(factor_f);
        }
      }
      else
      {
        factor_f = GenDivF(ratio_f, offset_f);
      }
    }
    else
    {
      factor_f = GenDivF(ratio_f, offset_f);
    }
    object_ptr = GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c);
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_b04_course_04_0013b088_tmp, value->ptr_c);
  }
  offset_f = GenMulF(GenSubF(level_f, ratio_f), 1000.0f);
  if (object_ptr->s8_282 == '\x03')
  {
    offset_f = GenDivF(offset_f, 500.0f);
  }
  else
  {
    offset_f = GenDivF(offset_f, 274.0f);
  }
  output_f_1 = GenDivF(GenMulF(value_f, offset_f), 23400.0f);
  offset_f = GenAddF(output_f_1, item_ptr->f32_77c);
  item_ptr->f32_77c = offset_f;
  if (1.0f < offset_f)
  {
    item_ptr->f32_77c = GenBitsF32((u32) 0x3f800000);
  }
  else
    if (offset_f < 0.0f)
  {
    item_ptr->f32_77c = GenBitsF32((u32) 0);
  }
  if (code_word)
  {
    if ((!token) && (0.0f < ratio_f))
    {
      bits = 1;
    }
    if (field_value)
    {
      raw_value = 0;
    }
    if ((ratio_f < 0.0f) && (!data_word))
    {
      cell = 1;
    }
  }
  else
    if (field_value)
  {
    raw_value = 0;
  }
  item_ptr->u8_780 = 0;
  if (token)
  {
    item_ptr->u8_780 = 5;
  }
  else
  {
    if ((((!raw_value) || payload) || (time_f <= 0.0f)) || (output_f <= 0.0f))
    {
      if (!bits)
      {
        if (cell && (output_f < 0.0f))
        {
          item_ptr->u8_780 = 2;
        }
        goto label_14;
      }
      slot_value = item_ptr->u8_780;
    }
    else
    {
      item_ptr->u8_780 = 1;
      slot_value = item_ptr->u8_780;
    }
    item_ptr->u8_780 = slot_value | 4;
  }
  label_14:
  if (raw_word)
  {
    slot_value = item_ptr->u8_780;
  }
  else
  {
    if (item_ptr->s8_781 == '\0')
      goto label_15;
    slot_value = item_ptr->u8_780;
  }

  item_ptr->u8_780 = slot_value | 8;
  label_15:
  if (0.0f < output_f_1)
  {
    item_ptr->u8_780 = item_ptr->u8_780 | 0x10;
  }
  else
    if (output_f_1 < 0.0f)
  {
    item_ptr->u8_780 = item_ptr->u8_780 | 0x20;
  }

  return GenAddF(factor_f, time_f);
}
