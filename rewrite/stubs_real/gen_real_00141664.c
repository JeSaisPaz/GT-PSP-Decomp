/* GT PSP EBOOT 0x00141664 - leaf helper */
#include "stubs_real.h"
void gen_real_00141664(Arg0Object_fdac23 *object, Arg1Object_be52b7 *value2)
{
  Frame_00141664 frame;
  s8 state;
  u8 word;
  u8 value;
  u8 data_word;
  u8 field_value;
  u8 result;
  s32 offset;
  LocalView_real_00141664_tmp2 *object_ptr;
  LocalView_real_00141664_tmp3 *item_ptr;
  LocalView_real_00141664_tmp4 *node_ptr;
  u32 delta;
  float *aux_ptr;
  LocalView_real_00141664_tmp6 *record_ptr;
  u8 *temp_ptr;
  LocalView_real_00141664_tmp7 *owner_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  record_ptr = (void *) GT_LOAD_P(LocalView_real_00141664_tmp6, object->ptr_8);
  result = FUN_00141630(value2);
  owner_ptr = (void *) GT_LOAD_P(LocalView_real_00141664_tmp7, object->ptr_c);
  record_ptr->u8_731 = result;
  temp_ptr = ((void *) owner_ptr) + 0x270;
  if ((record_ptr->s8_3 == '\x02') || ((value = 0, record_ptr->s8_e != '\0')))
  {
    value = 1;
  }
  frame.slot_5c = 0;
  frame.slot_58 = 0;
  offset = FUN_00149050(object->u32_0);
  if (!value)
  {
    object_ptr = (void *) gt_ptr_from_u32((u32) FUN_001405d8(object, 1));
    frame.slot_5c = 0;
    frame.slot_58 = offset;
    if ((object_ptr != 0) && ((frame.slot_5c = FUN_001404f8(object, 1, 0, 0), frame.slot_5c == 0)))
    {
      record_ptr->u8_731 = 0;
    }
  }
  data_word = 1;
  if ((record_ptr->s8_5f8 == '\0') || ((data_word = 0, offset != 0)))
  {
    label_1:
    state = ((u8) record_ptr->s8_731);

  }
  else
  {
    if (record_ptr->s8_69d == '\x04')
    {
      data_word = 1;
      goto label_1;
    }
    state = ((u8) record_ptr->s8_731);
  }
  if (((state != '\0') || data_word) && ((offset = FUN_001517bc(object), offset == 0)))
  {
    if (frame.slot_58 == 0)
    {
      if (data_word)
      {
        field_value = 0;
      }
      else
      {
        field_value = 1;
        if (value)
        {
          field_value = 0;
        }
      }
    }
    else
    {
      field_value = 0;
    }
    if (record_ptr->f32_57c <= 0.0f)
    {
      return;
    }
    if (((u8) record_ptr->s8_5f9) != '\0')
    {
      scale_f = 0.0f;
      if (record_ptr->f32_534 <= 0.0f)
      {
        return;
      }
      delta_f = 1.0f;
      weight_f = 1.0f;
      time_f = 1.0f;
      rate_f = 0.0f;
      offset = 0;
      word = *temp_ptr;
      do
      {
        delta = (u32) word;
        if (delta == 1)
        {
          if (offset < 2)
            goto label_2;
        }
        else
          if (((delta != 0) && (2 < (delta - 5))) || (1 < offset))
        {
          label_2:
          object_ptr = (void *) FUN_00151300(object, offset);

          item_ptr = (void *) FUN_c9b8_0013e68c(owner_ptr, offset, object_ptr->u8_e9);
          ratio_f = object_ptr->f32_3c;
          if (field_value)
          {
            if (item_ptr->s8_251 == '\0')
            {
              factor_f = (float) FUN_00345cc8(gt_fpu_from_bits(object_ptr->u32_24));
              factor_f = GenMulF(factor_f, GenMulF((float) gen_u8_004da66f, 0.2777778f));
            }
            else
            {
              node_ptr = (void *) FUN_001514a8(object, offset);
              factor_f = GenAddF(GenMulF(node_ptr->f32_10, object_ptr->f32_2c), GenMulF(node_ptr->f32_c, object_ptr->f32_30));
            }
            if (factor_f < 0.0f)
            {
              factor_f = GenNegF(factor_f);
            }
            if (0.0f < object_ptr->f32_54)
            {
              if (rate_f < factor_f)
              {
                rate_f = factor_f;
              }
              label_3:
              if (ratio_f < delta_f)
              {
                weight_f = item_ptr->f32_164;
                time_f = object_ptr->f32_38;
                delta_f = ratio_f;
              }

            }
          }
          else
            if (0.0f < object_ptr->f32_54)
            goto label_3;
          scale_f = GenAddF(scale_f, GenMulF(object_ptr->f32_58, *((float *) ((temp_ptr + ((offset >> 1) * 4)) + 0xa8))));
        }
        offset = offset + 1;
        if (offset == 4)
          goto label_4;
        word = *temp_ptr;
      }
      while (1);
    }
  }
  goto label_5;
  label_4:
  if (!data_word)
  {
    weight_f = GenMulF(weight_f, value2->f32_2c);
  }

  if (gen_u8_004da698 == '\0')
  {
    delta = (u32) owner_ptr->u8_272;
  }
  else
  {
    ratio_f = record_ptr->f32_6c4;
    factor_f = GenMulF((float) gen_u8_004da699, 2.777778f);
    if (factor_f < ratio_f)
    {
      value_f = GenMulF((float) gen_u8_004da69b, 0.01f);
      if (ratio_f < GenMulF((float) gen_u8_004da69a, 2.777778f))
      {
        value_f = GenMulF(value_f, GenDivF(GenSubF(ratio_f, factor_f), GenSubF(GenMulF((float) gen_u8_004da69a, 2.777778f), factor_f)));
      }
      weight_f = GenMulF(weight_f, GenAddF(value_f, 1.0f));
      delta = (u32) owner_ptr->u8_272;
    }
    else
    {
      delta = (u32) owner_ptr->u8_272;
    }
  }
  scale_f = GenAddF(GenMulF(record_ptr->f32_6ac, *((float *) ((temp_ptr + (delta * 4)) + 0xa8))), scale_f);
  if (record_ptr->u8_5f8 == 0)
  {
    scale_f = GenNegF(scale_f);
  }
  ratio_f = GenDivF(scale_f, *((float *) ((temp_ptr + (((u32) record_ptr->u8_5f8) * 4)) + 0x58)));
  offset = FUN_00157bc4(temp_ptr);
  if ((offset != 0) && (record_ptr->s8_5f8 != '\0'))
  {
    ratio_f = GenDivF(scale_f, GenMulF(owner_ptr->f32_2cc, record_ptr->f32_5f0));
  }
  scale_f = 3.0f;
  ratio_f = GenDivF(ratio_f, record_ptr->f32_57c);
  if (!data_word)
  {
    scale_f = value2->f32_20;
  }
  if (frame.slot_58 == 0)
  {
    scale_f = GenAddF(ratio_f, GenMulF(GenMulF(scale_f, time_f), GenSubF(delta_f, weight_f)));
  }
  else
  {
    scale_f = GenDivF(GenMulF(GenMulF(value2->f32_20, 5.0f), (float) ((((s32) (((u32) (s32) (*(u16 *) (void *) (((u8 *) owner_ptr) + 0x23c))) + ((u32) owner_ptr->u16_2a6))) >> 1) - ((s32) record_ptr->s16_58e))), (float) (*(u16 *) (void *) (((u8 *) owner_ptr) + 0x23c)));
  }
  if (0.0f <= scale_f)
  {
    if (1.0f < scale_f)
    {
      scale_f = 1.0f;
      goto label_6;
    }
    delta_f = record_ptr->f32_580;
  }
  else
  {
    scale_f = 0.0f;
    label_6:
    delta_f = record_ptr->f32_580;

  }
  delta_f = GenDivF(delta_f, GenAddF(record_ptr->f32_57c, delta_f));
  weight_f = GenSubF(1.0f, delta_f);
  scale_f = GenAddF(delta_f, GenMulF(scale_f, weight_f));
  if (field_value)
  {
    factor_f = value2->f32_28;
    time_f = 1.0f;
    if (factor_f < rate_f)
    {
      if (frame.slot_5c == 0)
      {
        time_f = GenMulF(GenSubF(rate_f, factor_f), value2->f32_24);
      }
      else
      {
        time_f = (float) FUN_0014b1a0(frame.slot_5c);
        time_f = GenMulF(GenSubF(rate_f, factor_f), time_f);
      }
      time_f = GenSubF(1.0f, time_f);
      if (time_f < 0.0f)
      {
        time_f = 0.0f;
      }
      /* t * (r * g), as the EBOOT: the other order differs in the last bit and the car takes another line. */
      if ((gen_data_004eeea0 != 0) && ((time_f = GenMulF(time_f, GenMulF(ratio_f, gen_fdata_004eee9c)), 1.0f < time_f)))
      {
        time_f = 1.0f;
      }
      time_f = GenAddF(delta_f, GenMulF(time_f, weight_f));
    }
    if (time_f < scale_f)
    {
      scale_f = time_f;
    }
  }
  if (record_ptr->f32_6c4 < 27.777779f)
  {
    if (scale_f < 1.0f)
    {
      if (((u8) record_ptr->s8_731) == '\0')
      {
        delta_f = record_ptr->f32_534;
      }
      else
      {
        record_ptr->u8_731 = 2;
        delta_f = record_ptr->f32_534;
      }
    }
    else
    {
      delta_f = record_ptr->f32_534;
    }
    record_ptr->f32_534 = GenMulF(scale_f, delta_f);
    label_5:
    FUN_00141654(record_ptr);

    return;
  }
  delta_f = record_ptr->f32_534;
  aux_ptr = &record_ptr->f32_570;
  scale_f = GenAddF(record_ptr->f32_574, GenMulF(GenAddF(GenMulF(GenSubF(GenMulF(GenMulF(scale_f, delta_f), 1.1f), record_ptr->f32_570), 500.0f), GenMulF(record_ptr->f32_574, -50.0f)), 0.016683333f));
  record_ptr->f32_574 = scale_f;
  scale_f = GenAddF(record_ptr->f32_570, GenMulF(scale_f, 0.016683333f));
  record_ptr->f32_570 = scale_f;
  if (delta_f < scale_f)
  {
    record_ptr->f32_570 = delta_f;
    record_ptr->f32_574 = GenBitsF32((u32) 0);
  }
  else
  {
    if (0.0f <= scale_f)
    {
      scale_f = *aux_ptr;
      goto label_7;
    }
    record_ptr->f32_574 = GenBitsF32((u32) 0);
    record_ptr->f32_570 = GenBitsF32((u32) 0);
  }
  scale_f = *aux_ptr;
  label_7:
  if (scale_f < delta_f)
  {
    if (((u8) record_ptr->s8_731) == '\0')
    {
      record_ptr->f32_534 = scale_f;
    }
    else
    {
      record_ptr->u8_731 = 2;
      record_ptr->f32_534 = *aux_ptr;
    }
  }

  return;
}
