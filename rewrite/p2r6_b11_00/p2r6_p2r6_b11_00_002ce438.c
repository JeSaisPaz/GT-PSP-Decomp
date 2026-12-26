/* GT PSP EBOOT 0x002ce438 - leaf helper */
#include "p2r6_b11_00.h"
void p2r6_p2r6_b11_00_002ce438(Arg2Object_32f162 *value3, u32 value4, float fvalue, float fvalue2)
{
  Frame_002ce438 frame;
  u8 word;
  s16 state;
  LocalView_p2r6_b11_00_002ce438_tmp *object_ptr;
  u32 data_word;
  u8 field_value;
  LocalView_p2r6_b11_00_002ce438_tmp3 *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  (void) fvalue;
  if (fvalue2 < 0.0f)
  {
    fvalue2 = 0.0f;
  }
  else
  {
    factor_f = 1.5707964f;
    if (1.0f <= fvalue2)
      goto label_1;
  }
  factor_f = GenMulF(fvalue2, 1.5707964f);
  label_1:
  factor_f = (float) FUN_00345cc8(factor_f);

  if (factor_f <= 0.0f)
  {
    state = value3->s16_2aa;
    while (((-1) < state) && ((object_ptr = (LocalView_p2r6_b11_00_002ce438_tmp *) (((u8 *) (((void *) value3) + 0x2a4)) + (state * 0x7c)), object_ptr != ((void *) ((__INTPTR_TYPE__) (-0xc))))))
    {
      item_ptr = GT_LOAD_P(LocalView_p2r6_b11_00_002ce438_tmp3, object_ptr->ptr_28);
      if (item_ptr == 0)
      {
        state = object_ptr->s16_1a;
      }
      else
      {
        item_ptr->u8_1f = 0;
        item_ptr->f32_8 = GenBitsF32((u32) 0);
        item_ptr->f32_c = GenBitsF32((u32) 0);
        state = object_ptr->s16_1a;
      }
    }

    return;
  }
  state = value3->s16_2aa;
  do
  {
    while (1)
    {
      if (state < 0)
      {
        return;
      }
      object_ptr = ((void *) value3) + (state * 0x7c);
      item_ptr = ((void *) object_ptr) + 0x2b0;
      if (item_ptr == 0)
      {
        return;
      }
      if ((object_ptr->s32_2c4 == object_ptr->s32_2f4) && (object_ptr->s32_2c8 == object_ptr->s32_2f8))
        break;
      if (object_ptr->s32_2f4 == 0)
      {
        FUN_002ce03c(value3, item_ptr, value4);
        data_word = object_ptr->u32_2f4;
      }
      else
      {
        FUN_002cdf9c(value3, item_ptr, &object_ptr->s32_2f4, value4);
        data_word = object_ptr->u32_2f4;
      }
      object_ptr->u32_2c4 = data_word;
      object_ptr->u32_2c8 = object_ptr->u32_2f8;
      if (GT_LOAD_P(LocalView_p2r6_b11_00_002ce438_tmp3, object_ptr->ptr_2cc) != 0)
      {
        GT_LOAD_P(LocalView_p2r6_b11_00_002ce438_tmp3, object_ptr->ptr_2cc)->u8_21 = object_ptr->s8_30c != '\0';
        item_ptr = GT_LOAD_P(LocalView_p2r6_b11_00_002ce438_tmp3, object_ptr->ptr_2cc);
        goto label_2;
      }
      label_3:
      state = object_ptr->s16_2be;

    }

    item_ptr = GT_LOAD_P(LocalView_p2r6_b11_00_002ce438_tmp3, object_ptr->ptr_2cc);
    label_2:
    if (item_ptr != 0)
    {
      word = object_ptr->u8_309;
      field_value = word & 1;
      if (object_ptr->s8_30c != '\0')
      {
        field_value = ((word & (object_ptr->u8_308 | (~(word >> 1)))) & 1) | (item_ptr->s8_1f != '\0');
      }
      item_ptr->u8_1e = object_ptr->u8_308 & 1;
      value_f = 0.0f;
      item_ptr->u8_1f = field_value;
      weight_f = GenMulF(factor_f, object_ptr->f32_2fc);
      if (weight_f == 0.0f)
      {
        item_ptr->f32_c = weight_f;
      }
      else
      {
        FUN_b23f_00346a68(frame.slot_50, ((void *) object_ptr) + 0x2d0, ((void *) value3) + 0x210);
        ratio_f = (float) FUN_888e_00346720(frame.slot_50);
        scale_f = object_ptr->f32_320;
        value_f = GenSqrtF(ratio_f);
        if (GenSqrtF(ratio_f) < scale_f)
        {
          value_f = scale_f;
        }
        weight_f = GenMulF(weight_f, GenDivF(scale_f, value_f));
        value_f = GenAbsF(GenMulF(weight_f, object_ptr->f32_324));
        item_ptr->f32_c = weight_f;
      }
      item_ptr->f32_8 = value_f;
      goto label_3;
    }

    state = object_ptr->s16_2be;
  }
  while (1);
}
