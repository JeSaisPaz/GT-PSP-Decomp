/* GT PSP EBOOT 0x001ee5e0 - leaf helper */
#include "p2r5_b07_01.h"
u32 p2r5_p2r5_b07_01_001ee5e0(Arg0Object_204eb7 *value, Arg1Object_c181ed *object2)
{
  Frame_001ee5e0 frame;
  u32 word;
  s32 offset;
  u32 result;
  s32 *aux_ptr;
  LocalView_p2r5_b07_01_001ee5e0_ptr2 *object_ptr;
  u32 delta;
  GT_PTR32(s32) *temp_ptr;
  u32 state;
  FnPtr_001ee5e0_ptr4 data_word;
  u32 *call_ptr;
  GT_PTR32(s32) *data_ptr;
  float value_f;
  float scale_f;
  FUN_00203b70(value, object2);
  object2->u8_118 = 1;
  GT_LOAD_FN(Vcall_001ee5e0_2, GT_LOAD_P(Vtable_001ee5e0_object2, object2->ptr_0)->ptr_110)(object2, (value->u32_1a0 & 0xff) >> 6);
  offset = FUN_73c9_00202ec8(value);
  if (offset == 1)
  {
    data_word = GT_LOAD_FN(FnPtr_001ee5e0_ptr4, GT_LOAD_P(Vtable_001ee5e0_object2, object2->ptr_0)->ptr_108);
    result = FUN_23e6_00202e94(value, 0);
    (*data_word)(object2, result);
  }
  FUN_001dc570(&frame.slot_110, value);
  GT_STORE_P(frame.slot_ec , GT_LOAD_P(void, value->voidptr_25c));
  frame.slot_e0 = value->s32_254;
  frame.slot_d8 = value->s32_258;
  frame.slot_d0 = value->s32_250;
  frame.slot_cc = value->s32_268;
  GT_STORE_P(frame.slot_e8 , GT_LOAD_P(void, value->voidptr_24c));
  frame.slot_e4 = value->s32_260;
  frame.slot_d4 = value->s32_264;
  data_ptr = (void *) (&frame.slot_ec);
  frame.slot_dc = frame.slot_110;
  value_f = (float) FUN_001a4b68(object2);
  scale_f = (float) FUN_001a4b80(object2);
  object_ptr = GT_LOAD_P(LocalView_p2r5_b07_01_001ee5e0_ptr2, frame.slot_ec);
  state = 0;
  delta = 0;
  aux_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b07_01_001ee5e0_ptr2, frame.slot_ec);
  temp_ptr = data_ptr;
  while (1)
  {
    word = delta & 0x1f;
    temp_ptr = (GT_PTR32(s32) *) (((u8 *) temp_ptr) + 4);
    delta = delta + 1;
    if (aux_ptr != 0)
    {
      state = state | (1 << word);
    }
    if (delta == 9)
      break;
    aux_ptr = GT_LOAD_P(s32, *temp_ptr);
  }

  if (state == 1)
  {
    if (GT_LOAD_P(LocalView_p2r5_b07_01_001ee5e0_ptr2, frame.slot_ec) != 0)
    {
      offset = GT_LOAD_FN(Vcall_001ee5e0_1, GT_LOAD_P(Vtable_001ee5e0_obj1, ((LocalView_p2r5_b07_01_001ee5e0_obj1 *) GT_LOAD_P(LocalView_p2r5_b07_01_001ee5e0_ptr2, frame.slot_ec))->ptr_0)->ptr_28)(GT_LOAD_P(LocalView_p2r5_b07_01_001ee5e0_ptr2, frame.slot_ec), 0, 0, gt_ptr_from_u32(0x9), gt_ptr_from_u32(0x1));
      if (offset != 0)
      {
        object2->u8_118 = 1;
        GT_STORE_P(object2->ptr_11c , object_ptr);
        frame.slot_108 = value->f32_26c;
        frame.slot_c4 = value->f32_270;
        frame.slot_c0 = GenSubF(scale_f, frame.slot_c4);
        frame.slot_f8 = GenDivF(frame.slot_108, gt_fpu_cvt_s_w((s32) object_ptr->s16_12));
        frame.slot_104 = GenSubF(value_f, frame.slot_108);
        frame.slot_b4 = GenDivF(frame.slot_c4, gt_fpu_cvt_s_w((s32) ((s16) object_ptr->s32_14)));
        frame.slot_10c = gen_data_004dab30;
        frame.slot_fc = gen_data_004dab40;
        frame.slot_f0 = gen_data_004dab4c;
        frame.slot_c8 = gen_data_004dab10;
        frame.slot_f4 = GenSubF(1.0f, frame.slot_f8);
        frame.slot_b8 = GenBitsF32((u32) gen_data_004dab20);
        frame.slot_b0 = GenSubF(1.0f, frame.slot_b4);
        frame.slot_ac = GenBitsF32((u32) gen_data_004dab2c);
        frame.slot_100 = value_f;
        frame.slot_bc = scale_f;
        FUN_001ee028(value, object2, object_ptr, &frame.slot_10c, &frame.slot_c8);
        FUN_001ee028(value, object2, object_ptr, &frame.slot_10c, &frame.slot_c4);
        FUN_001ee028(value, object2, object_ptr, &frame.slot_10c, &frame.slot_c0);
        (void) offset;
        goto label_1;
      }
      goto label_2;
    }
    label_3:
    if ((frame.slot_e0 != 0) || ((frame.slot_58 = 0.0f, frame.slot_d4 != 0)))
      goto label_2;

    label_4:
    if ((GT_LOAD_P(s32, frame.slot_e8) != 0) || ((frame.slot_74 = 0.0f, frame.slot_e4 != 0)))
      goto label_5;

    label_6:
    if (frame.slot_d8 == 0)
    {
      frame.slot_48 = 0.0f;
      if (frame.slot_cc != 0)
        goto label_7;
    }
    else
    {
      frame.slot_48 = value->f32_26c;
    }

  }
  else
  {
    if (GT_LOAD_P(LocalView_p2r5_b07_01_001ee5e0_ptr2, frame.slot_ec) == 0)
      goto label_3;
    label_2:
    frame.slot_58 = value->f32_26c;

    if (object_ptr == 0)
      goto label_4;
    label_5:
    frame.slot_74 = value->f32_270;

    if (frame.slot_e4 == 0)
      goto label_6;
    label_7:
    frame.slot_48 = value->f32_26c;

  }
  if (frame.slot_d4 == 0)
  {
    if (frame.slot_d0 == 0)
    {
      frame.slot_8c = 0.0f;
      if (frame.slot_cc != 0)
      {
        frame.slot_8c = value->f32_270;
      }
    }
    else
    {
      frame.slot_8c = value->f32_270;
    }
  }
  else
  {
    frame.slot_8c = value->f32_270;
  }
  frame.slot_48 = GenSubF(value_f, frame.slot_48);
  frame.slot_8c = GenSubF(scale_f, frame.slot_8c);
  offset = 0;
  frame.slot_c8 = 0;
  frame.slot_c4 = 0.0f;
  frame.slot_c0 = frame.slot_58;
  frame.slot_bc = frame.slot_74;
  frame.slot_b8 = frame.slot_58;
  frame.slot_b4 = 0.0f;
  frame.slot_b0 = frame.slot_48;
  frame.slot_ac = frame.slot_74;
  frame.slot_a8 = frame.slot_48;
  frame.slot_a4 = 0;
  frame.slot_a0 = value_f;
  frame.slot_9c = frame.slot_74;
  frame.slot_98 = 0;
  frame.slot_94 = frame.slot_74;
  frame.slot_90 = frame.slot_58;
  frame.slot_88 = frame.slot_58;
  frame.slot_84 = frame.slot_74;
  frame.slot_80 = frame.slot_48;
  frame.slot_7c = frame.slot_8c;
  frame.slot_78 = frame.slot_48;
  frame.slot_70 = value_f;
  frame.slot_6c = frame.slot_8c;
  frame.slot_68 = 0;
  frame.slot_64 = frame.slot_8c;
  frame.slot_60 = frame.slot_58;
  frame.slot_5c = scale_f;
  frame.slot_54 = frame.slot_8c;
  frame.slot_50 = frame.slot_48;
  frame.slot_4c = scale_f;
  frame.slot_44 = frame.slot_8c;
  frame.slot_40 = value_f;
  frame.slot_3c = scale_f;
  object_ptr = GT_LOAD_P(LocalView_p2r5_b07_01_001ee5e0_ptr2, frame.slot_ec);
  call_ptr = &frame.slot_c8;
  while (1)
  {
    offset = offset + 1;
    data_ptr = (GT_PTR32(s32) *) (((u8 *) data_ptr) + 4);
    if (object_ptr != 0)
    {
      FUN_001edaec(value, object2, object_ptr, call_ptr);
    }
    if (offset == 9)
      break;
    object_ptr = (void *) (GT_LOAD_P(s32, *data_ptr));
    call_ptr = (u32 *) (((u8 *) call_ptr) + 16);
  }

  (void) offset;
  label_1:
  GT_LOAD_FN(Vcall_001ee5e0_3, GT_LOAD_P(Vtable_001ee5e0_object2, object2->ptr_0)->ptr_114)(object2);

  FUN_001a4c24(object2);
  FUN_00203ce0(value, object2);
  return FUN_002579ec(&frame.slot_110);
}
