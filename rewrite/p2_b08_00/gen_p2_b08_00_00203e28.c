/* GT PSP EBOOT 0x00203e28 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00203e28(Arg0Object_43c628 *value, Arg1Object_cb46e5 *object2)
{
  Frame_00203e28 frame;
  void *aux_ptr;
  u32 word;
  LocalView_p2_b08_00_00203e28_tmp3 *object_ptr;
  FnPtr_00203e28_ptr data_word;
  float value_f;
  float scale_f;
  float ratio_f;
  FUN_00203b70(value, object2);
  FUN_001a4c24(object2);
  GT_LOAD_FN(Vcall_00203e28_1, GT_LOAD_P(Vtable_00203e28_object2, object2->ptr_0)->ptr_110)(object2, (value->u32_1a0 & 0xff) >> 6);
  value_f = FUN_001a4b68(object2);
  scale_f = FUN_001a4b80(object2);
  word = value->u32_1a0;
  if ((word & 4) != 0)
  {
    ratio_f = (float) FUN_001a4bf4(object2);
    if (1.0f <= ratio_f)
    {
      GT_LOAD_FN(Vcall_00203e28_2, GT_LOAD_P(Vtable_00203e28_object2, object2->ptr_0)->ptr_150)(object2);
      word = value->u32_1a0;
    }
    else
    {
      word = value->u32_1a0;
    }
  }
  if ((word & 0x20) == 0)
  {
    object_ptr = gt_ptr_from_u32(FUN_00202ec8(value_f, value));
    if (object_ptr == ((void *) 1))
    {
      data_word = GT_LOAD_FN(FnPtr_00203e28_ptr, GT_LOAD_P(Vtable_00203e28_object2, object2->ptr_0)->ptr_108);
      aux_ptr = FUN_00202e94(value, 0);
      (*data_word)(object2, aux_ptr);
      if (((value->u32_1a0 & 0x20) != 0) || (1.1920929e-07f <= GenAbsF(value->f32_11c)))
      {
        FUN_604c_001a5654(value_f, scale_f, object2, 0, 0, value->f32_11c);
        word = value->u32_1a0;
      }
      else
      {
        object_ptr = FUN_5caa_001a4b20(value_f, object2);
        if ((1.1920929e-07f <= GenAbsF(object_ptr->f32_4)) || (1.1920929e-07f <= GenAbsF(object_ptr->f32_c)))
        {
          FUN_cc8e_001a5654(value_f, scale_f, value->f32_11c, object2, 0, 0);
          word = value->u32_1a0;
        }
        else
        {
          FUN_002033e0(value_f, scale_f, value, object2);
          word = value->u32_1a0;
        }
      }
    }
    else
    {
      object_ptr = gt_ptr_from_u32(FUN_91c7_00202ec8(value));
      if (object_ptr == ((void *) 4))
      {
        aux_ptr = FUN_00202e94(value, 0);
        FUN_0043_0016018c(frame.slot_60, aux_ptr);
        aux_ptr = FUN_00202e94(value, 1);
        FUN_0043_0016018c(frame.slot_50, aux_ptr);
        aux_ptr = FUN_00202e94(value, 2);
        FUN_0043_0016018c(frame.slot_40, aux_ptr);
        aux_ptr = FUN_00202e94(value, 3);
        FUN_0043_0016018c(frame.slot_30, aux_ptr);
        FUN_a1cd_001a5654(value_f, scale_f, value->f32_11c, object2, 0, frame.slot_60);
        word = value->u32_1a0;
      }
      else
      {
        word = value->u32_1a0;
      }
    }
  }
  else
  {
    FUN_001a8ca0(value_f, scale_f, object2, ((void *) value) + 0xe8, ((void *) value) + 0xf4, ((void *) value) + 0x100, 0);
    word = value->u32_1a0;
  }
  if ((word & 4) == 0)
  {
    object_ptr = (void *) GT_LOAD_P(Vtable_00203e28_object2, object2->ptr_0);
  }
  else
  {
    ratio_f = (float) FUN_001a4bf4(object2);
    object_ptr = (void *) GT_LOAD_P(Vtable_00203e28_object2, object2->ptr_0);
    if (1.0f <= ratio_f)
    {
      GT_LOAD_FN(Vcall_00203e28_2, GT_LOAD_P(Vtable_00203e28_object2, object2->ptr_0)->ptr_154)(object2);
      object_ptr = (void *) GT_LOAD_P(Vtable_00203e28_object2, object2->ptr_0);
    }
  }
  GT_LOAD_FN(Vcall_00203e28_2, GT_LOAD_P(Vtable_00203e28_object2, object2->ptr_0)->ptr_114)(object2);
  FUN_00203ce0(value, object2);
  return;
}
