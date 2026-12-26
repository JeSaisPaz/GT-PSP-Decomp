/* GT PSP EBOOT 0x00211f08 - leaf helper */
#include "p2r8_b08_00.h"
u32 p2r8_p2r8_b08_00_00211f08(float fvalue, float fvalue2, Arg2Object_01ef8b *object3, Arg3Object_f62eb0 *value4, Arg4Object_b5c25e *object5, u32 value6)
{
  Frame_00211f08 frame;
  void *aux_ptr;
  s32 state;
  s32 *temp_ptr;
  u32 word;
  LocalView_p2r8_b08_00_00211f08_fval *object_ptr;
  LocalView_p2r8_b08_00_00211f08_ptr2 *item_ptr;
  s32 offset;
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
  aux_ptr = FUN_001620f4(object5);
  if (aux_ptr == 0)
  {
    return 0;
  }
  aux_ptr = FUN_00164c84(object5);
  if (aux_ptr == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(Vtable_00211f08_object5, object5->ptr_0);
  }
  else
  {
    FUN_0016635c(object5, 0, 0, &frame.slot_c0, &frame.slot_bc);
    limit_f = GenAddF(fvalue, frame.slot_c0);
    range_f = GenAddF(fvalue2, frame.slot_bc);
    FUN_00167260(&frame.slot_98, object5);
    frame.slot_98 = GenAddF(fvalue, frame.slot_98);
    frame.slot_94 = GenAddF(fvalue2, frame.slot_94);
    frame.slot_90 = GenAddF(fvalue, frame.slot_90);
    frame.slot_8c = GenAddF(fvalue2, frame.slot_8c);
    FUN_00167410(&frame.slot_88, object5);
    frame.slot_88 = GenAddF(fvalue, frame.slot_88);
    frame.slot_84 = GenAddF(fvalue2, frame.slot_84);
    frame.slot_80 = GenAddF(fvalue, frame.slot_80);
    frame.slot_7c = GenAddF(fvalue2, frame.slot_7c);
    frame.slot_6c = 0.0f;
    frame.slot_78 = 0.0f;
    frame.slot_74 = 0.0f;
    frame.slot_70 = 0.0f;
    aux_ptr = FUN_00211534(object3, &frame.slot_78);
    if (aux_ptr == 0)
    {
      label_1:
      FUN_002114e4(object3, &frame.slot_98, &frame.slot_88);

      frame.slot_64 = object3->s32_48;
      item_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_00211f08_ptr2, value4->ptr_4);
      frame.slot_50 = frame.slot_88;
      frame.slot_4c = frame.slot_84;
      frame.slot_48 = frame.slot_80;
      frame.slot_44 = frame.slot_7c;
      frame.slot_60 = frame.slot_98;
      frame.slot_5c = frame.slot_94;
      frame.slot_58 = frame.slot_90;
      frame.slot_54 = frame.slot_8c;
      if (item_ptr == GT_LOAD_P(void, value4->voidptr_8))
      {
        GT_STORE_P(frame.slot_68 , object5);
        frame.slot_40 = value6;
        fn_str_vector_m_insert_aux_004120cc(value4, item_ptr, &frame.slot_68);
      }
      else
      {
        aux_ptr = 0;
        if (item_ptr != 0)
        {
          item_ptr->u32_4 = frame.slot_64;
          GT_STORE_P(item_ptr->ptr_0 , object5);
          item_ptr->f32_14 = frame.slot_8c;
          item_ptr->f32_c = frame.slot_94;
          item_ptr->f32_10 = frame.slot_90;
          item_ptr->f32_8 = frame.slot_98;
          item_ptr->f32_1c = frame.slot_84;
          item_ptr->f32_24 = frame.slot_7c;
          item_ptr->f32_20 = frame.slot_80;
          item_ptr->f32_18 = frame.slot_88;
          item_ptr->u32_28 = value6;
          aux_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_00211f08_ptr2, value4->ptr_4);
        }
        GT_STORE_P(value4->ptr_4 , (void *) (((u8 *) aux_ptr) + 0x2c));
      }
      if (object5 != GT_LOAD_P(void, object3->voidptr_34))
      {
        return 1;
      }
      if (((void *) (&object3->s32_14)) != (&frame.slot_98))
      {
        object3->s32_14 = (s32) gt_fpu_bits(frame.slot_98);
        object3->s32_20 = (s32) gt_fpu_bits(frame.slot_8c);
        object3->s32_18 = (s32) gt_fpu_bits(frame.slot_94);
        object3->s32_1c = (s32) gt_fpu_bits(frame.slot_90);
      }
      if (((void *) (&object3->s32_24)) == (&frame.slot_88))
      {
        return 1;
      }
      object3->s32_24 = (s32) gt_fpu_bits(frame.slot_88);
      object3->s32_30 = (s32) gt_fpu_bits(frame.slot_7c);
      object3->s32_28 = (s32) gt_fpu_bits(frame.slot_84);
      object3->s32_2c = (s32) gt_fpu_bits(frame.slot_80);
      return 1;
    }
    value_f = fvalue;
    if (fvalue <= frame.slot_78)
    {
      value_f = frame.slot_78;
    }
    level_f = fvalue2;
    if (fvalue2 <= frame.slot_74)
    {
      level_f = frame.slot_74;
    }
    if (frame.slot_70 < limit_f)
    {
      limit_f = frame.slot_70;
    }
    if (frame.slot_6c < range_f)
    {
      range_f = frame.slot_6c;
    }
    if ((limit_f <= value_f) || (range_f <= level_f))
    {
      limit_f = value_f;
      range_f = level_f;
    }
    time_f = frame.slot_78;
    if (frame.slot_78 < frame.slot_98)
    {
      time_f = frame.slot_98;
    }
    offset_f = frame.slot_74;
    if (frame.slot_74 < frame.slot_94)
    {
      offset_f = frame.slot_94;
    }
    scale_f = frame.slot_70;
    if (frame.slot_90 <= frame.slot_70)
    {
      scale_f = frame.slot_90;
    }
    rate_f = frame.slot_6c;
    if (frame.slot_8c <= frame.slot_6c)
    {
      rate_f = frame.slot_8c;
    }
    if ((scale_f <= time_f) || (rate_f <= offset_f))
    {
      scale_f = time_f;
      rate_f = offset_f;
    }
    weight_f = frame.slot_78;
    if (frame.slot_78 < frame.slot_88)
    {
      weight_f = frame.slot_88;
    }
    delta_f = frame.slot_74;
    if (frame.slot_74 < frame.slot_84)
    {
      delta_f = frame.slot_84;
    }
    ratio_f = frame.slot_70;
    if (frame.slot_80 <= frame.slot_70)
    {
      ratio_f = frame.slot_80;
    }
    factor_f = frame.slot_6c;
    if (frame.slot_7c <= frame.slot_6c)
    {
      factor_f = frame.slot_7c;
    }
    if ((ratio_f <= weight_f) || (factor_f <= delta_f))
    {
      ratio_f = weight_f;
      factor_f = delta_f;
    }
    frame.slot_98 = time_f;
    frame.slot_94 = offset_f;
    frame.slot_90 = scale_f;
    frame.slot_8c = rate_f;
    frame.slot_88 = weight_f;
    frame.slot_84 = delta_f;
    frame.slot_80 = ratio_f;
    frame.slot_7c = factor_f;
    if (0.0f < GenSubF(limit_f, value_f))
    {
      if (0.0f < GenSubF(range_f, level_f))
        goto label_1;
      aux_ptr = (void *) GT_LOAD_P(Vtable_00211f08_object5, object5->ptr_0);
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(Vtable_00211f08_object5, object5->ptr_0);
    }
  }
  aux_ptr = (void *) GT_LOAD_FN(Vcall_00211f08_1, GT_LOAD_P(Vtable_00211f08_object5, object5->ptr_0)->ptr_19c)(object5);
  word = 0;
  if (aux_ptr != 0)
  {
    aux_ptr = FUN_00164c38(object5);
    word = 0;
    if ((aux_ptr != 0) && (0 < object5->s32_f0))
    {
      if (object3->s32_0 == 0)
      {
        if (object5 == GT_LOAD_P(void, object3->voidptr_38))
        {
          FUN_0016635c(object5, 0, 0, &frame.slot_bc, &frame.slot_c0);
          frame.slot_a0 = GenAddF(fvalue, frame.slot_bc);
          frame.slot_9c = GenAddF(fvalue2, frame.slot_c0);
          object_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_00211f08_fval, object3->ptr_40);
          frame.slot_a8 = fvalue;
          frame.slot_a4 = fvalue2;
          if (object_ptr == GT_LOAD_P(void, object3->voidptr_44))
          {
            fn_str_vector_m_insert_aux_b23f_00412984(((void *) object3) + 0x3c, object_ptr, &frame.slot_a8);
          }
          else
          {
            if (object_ptr == 0)
            {
              aux_ptr = 0;
            }
            else
            {
              object_ptr->f32_c = frame.slot_9c;
              object_ptr->f32_8 = frame.slot_a0;
              object_ptr->f32_0 = fvalue;
              object_ptr->f32_4 = fvalue2;
              aux_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_00211f08_fval, object3->ptr_40);
            }
            GT_STORE_P(object3->ptr_40 , (void *) (((u8 *) aux_ptr) + 0x10));
          }
          object3->s32_48 = object3->s32_48 + 1;
          aux_ptr = (void *) GT_LOAD_P(Vtable_00211f08_object5, object5->ptr_0);
        }
        else
        {
          aux_ptr = (void *) GT_LOAD_P(Vtable_00211f08_object5, object5->ptr_0);
        }
        aux_ptr = (void *) GT_LOAD_FN(Vcall_00211f08_1, GT_LOAD_P(Vtable_00211f08_object5, object5->ptr_0)->ptr_198)(object5);
        if (aux_ptr == 0)
        {
          aux_ptr = GT_LOAD_P(void, object5->voidptr_f4);
        }
        else
        {
          FUN_0016635c(object5, 0, 0, &frame.slot_c0, &frame.slot_bc);
          frame.slot_b0 = GenAddF(fvalue, frame.slot_c0);
          frame.slot_ac = GenAddF(fvalue2, frame.slot_bc);
          frame.slot_b8 = fvalue;
          frame.slot_b4 = fvalue2;
          FUN_00211da8(object3, &frame.slot_b8);
          aux_ptr = GT_LOAD_P(void, object5->voidptr_f4);
        }
      }
      else
      {
        aux_ptr = GT_LOAD_P(void, object5->voidptr_f4);
      }
      word = 0;
      if (aux_ptr != 0)
      {
        offset = 0;
        do
        {
          FUN_e39f_0016635c(aux_ptr, &frame.slot_bc, 0, 0, 0);
          limit_f = GenAddF(frame.slot_bc, fvalue);
          FUN_e7d5_0016635c(aux_ptr, 0, &frame.slot_bc, 0, 0);
          state = p2r8_p2r8_b08_00_00211f08(limit_f, GenAddF(frame.slot_bc, fvalue2), object3, value4, aux_ptr, offset);
          if (state != 0)
          {
            word = 1;
          }
          aux_ptr = FUN_91c7_00164a38(aux_ptr);
          offset = offset + 1;
        }
        while (aux_ptr != 0);
      }
      if (object3->s32_0 == 0)
      {
        aux_ptr = (void *) GT_LOAD_FN(Vcall_00211f08_1, GT_LOAD_P(Vtable_00211f08_object5, object5->ptr_0)->ptr_198)(object5);
        if (aux_ptr == 0)
        {
          temp_ptr = GT_LOAD_P(void, object3->voidptr_38);
        }
        else
        {
          FUN_002115a4(object3);
          temp_ptr = GT_LOAD_P(void, object3->voidptr_38);
        }
        if (((void *) object5) == temp_ptr)
        {
          GT_STORE_P(object3->ptr_40 , (void *) (((LocalView_p2r8_b08_00_00211f08_fval *) ((void *) GT_LOAD_P(LocalView_p2r8_b08_00_00211f08_fval, object3->ptr_40) + (-0x10)))));
          object3->s32_48 = object3->s32_48 + (-1);
        }
      }
    }
  }
  return word;
}
