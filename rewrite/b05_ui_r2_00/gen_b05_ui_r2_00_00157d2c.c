/* GT PSP EBOOT 0x00157d2c - leaf helper */
#include "b05_ui_r2_00.h"
float gen_b05_ui_r2_00_00157d2c(Arg0Object_e79761 *value)
{
  u8 word;
  LocalView_b05_ui_r2_00_00157d2c_tmp *object_ptr;
  s32 state;
  u32 status;
  LocalView_b05_ui_r2_00_00157d2c_tmp4 *item_ptr;
  void *cursor;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  weight_f = 1.0f;
  object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00157d2c_tmp, value->ptr_c);
  item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00157d2c_tmp4, value->ptr_8);
  cursor = ((void *) object_ptr) + 0x270;
  value_f = (float) FUN_0015149c(value);
  FUN_00157c94();
  status = (u32) item_ptr->u8_5f8;
  delta_f = GenBitsF32((u32) item_ptr->u32_534);
  time_f = item_ptr->f32_530;
  if (1 < status)
  {
    weight_f = *((float *) (((status * 4) + cursor) + 0x58));
  }
  if (item_ptr->s8_5f9 == '\x01')
  {
    if (status == 0)
    {
      item_ptr->f32_5f0 = weight_f;
      goto label_1;
    }
    factor_f = item_ptr->f32_5e8;
    weight_f = GenDivF(item_ptr->f32_590, factor_f);
    if (1.0f < weight_f)
    {
      weight_f = 1.0f;
    }
    else
    {
      scale_f = *((float *) (((((u32) object_ptr->u8_280) * 4) + cursor) + 0x58));
      if (weight_f < scale_f)
      {
        weight_f = scale_f;
      }
    }
    state = FUN_8379_00157ba4(cursor);
    if (state == 0)
    {
      scale_f = 1.0f;
      if (1 < status)
      {
        scale_f = *((float *) (((status * 4) + cursor) + 0x58));
      }
      if (scale_f < weight_f)
      {
        time_f = gen_data_004da4f4;
      }
      else
      {
        time_f = gen_data_004da4f0;
      }
      word = 1;
      if ((item_ptr->s8_e == '\0') && ((word = 0, item_ptr->s8_4 == '\0')))
      {
        word = 1;
      }
    }
    else
    {
      scale_f = 1.0f;
      ratio_f = GenMulF(GenMulF((float) object_ptr->u16_2b8, 0.10471976f), GenAddF(GenMulF(time_f, 0.4f), 0.6f));
      if (ratio_f < factor_f)
      {
        ratio_f = GenDivF(ratio_f, factor_f);
        scale_f = *((float *) (((((u32) object_ptr->u8_280) * 4) + cursor) + 0x58));
        if ((scale_f <= ratio_f) && ((scale_f = ratio_f, 1.0f < ratio_f)))
        {
          scale_f = 1.0f;
        }
      }
      word = 0;
      time_f = GenAddF(gen_fdata_004da4fc, GenMulF(time_f, GenSubF(gen_fdata_004da500, gen_fdata_004da4fc)));
    }
    if (weight_f != scale_f)
    {
      value_f = GenMulF(GenMulF(time_f, value_f), item_ptr->f32_5f0);
      if (weight_f < scale_f)
      {
        weight_f = GenAddF(weight_f, value_f);
        if (weight_f < scale_f)
          goto label_2;
        weight_f = scale_f;
      }
      else
      {
        weight_f = GenSubF(weight_f, value_f);
        if (scale_f < weight_f)
        {
          label_2:
          if (word)
          {
            item_ptr->u8_512 = 1;
          }

        }
        else
        {
          weight_f = scale_f;
        }
      }
    }
  }
  item_ptr->f32_5f0 = weight_f;
  label_1:
  value_f = (float) FUN_001451a0(delta_f, value);

  return GenMulF(weight_f, value_f);
}
