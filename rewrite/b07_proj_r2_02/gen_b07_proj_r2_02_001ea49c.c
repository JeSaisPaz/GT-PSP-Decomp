/* GT PSP EBOOT 0x001ea49c - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001ea49c(Arg0Object_208bd0 *value, Arg1Object_44f4c5 *object2)
{
  u8 *value_bytes = (u8 *) value;
  Frame_001ea49c frame;
  u8 word;
  u32 result;
  s32 state;
  LocalView_b07_proj_r2_02_001ea49c_ptr *object_ptr;
  FnPtr_001ea49c_ptr2 data_word;
  LocalView_b07_proj_r2_02_001ea49c_ptr3 *item_ptr;
  s32 offset;
  float value_f;
  float scale_f;
  if (value->u8_a68 == '\0')
  {
    data_word = GT_LOAD_FN(FnPtr_001ea49c_ptr2, GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0)->ptr_108);
    result = gt_u32_from_ptr(FUN_23e6_00202e94(value, 0));
    (*data_word)(object2, result);
    item_ptr = (void *) (&frame.slot_54);
    do
    {
      object_ptr = ((void *) item_ptr) + 4;
      FUN_001e0bb8(item_ptr);
      item_ptr = (void *) object_ptr;
    }
    while (((void *) (((u8 *) (&frame.slot_54)) + 12)) != object_ptr);
    FUN_1250_001dc570(&frame.slot_7c, value);
    if ((&frame.slot_54) != (&frame.slot_7c))
    {
      FUN_00257ad8(&frame.slot_54, frame.slot_7c);
    }
    FUN_4202_002579ec(&frame.slot_7c);
    if (frame.slot_50 != ((void *) (&value->u32_240)))
    {
      FUN_70d5_00257ad8(frame.slot_50, value->u32_240);
    }
    if ((&frame.slot_4c) != ((void *) (&value->u32_244)))
    {
      FUN_00257ad8(&frame.slot_4c, value->u32_244);
    }
    offset = 0;
    item_ptr = (void *) (&frame.slot_54);
    do
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001ea49c_ptr, item_ptr->ptr_0);
      offset = offset + 1;
      if ((object_ptr != 0) && ((state = GT_LOAD_FN(Vcall_001ea49c_3, GT_LOAD_P(Vtable_001ea49c_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr), state == 0)))
      {
        thunk_FUN_e187_001e0c14(&frame.slot_80, gen_arrs32_004f2ed8);
        if (((void *) item_ptr) != (&frame.slot_80))
        {
          FUN_70d5_00257ad8(item_ptr, frame.slot_80);
        }
        FUN_4202_002579ec(&frame.slot_80);
      }
      item_ptr = ((void *) item_ptr) + 4;
    }
    while (offset != 3);
    scale_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_264));
    if (value->u8_262 != '\0')
    {
      scale_f = value->f32_258;
    }
    if (value->s32_230 == 1)
    {
      scale_f = (float) FUN_001e9f44(value);
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0);
    }
    else
    {
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0);
    }
    GT_LOAD_FN(Vcall_001ea49c_1, GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0)->ptr_110)(object2, (value->u32_1a0 & 0xff) >> 6);
    offset = value->s32_22c;
    if (offset == 1)
    {
      value_f = value->f32_234;
      FUN_5ced_0016635c(value, 0, 0, &frame.slot_78, 0);
      result = frame.slot_78;
      FUN_fcbb_0016635c(value, 0, 0, 0, &frame.slot_78);
      frame.slot_64 = result;
      frame.slot_60 = frame.slot_78;
      FUN_001a6334(value_f, object2, ((void *) value) + 0x268, gt_fpu_trunc_w(scale_f), &frame.slot_64, &frame.slot_54);
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0);
    }
    else
      if (offset < 2)
    {
      if (offset == 0)
      {
        value_f = value->f32_234;
        FUN_5ced_0016635c(value, 0, 0, &frame.slot_78, 0);
        result = frame.slot_78;
        FUN_fcbb_0016635c(value, 0, 0, 0, &frame.slot_78);
        frame.slot_5c = result;
        frame.slot_58 = frame.slot_78;
        FUN_001a61c0(value_f, object2, ((void *) value) + 0x268, gt_fpu_trunc_w(scale_f), &frame.slot_5c, &frame.slot_54);
        offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0);
      }
      else
      {
        offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0);
      }
    }
    else
      if (offset == 2)
    {
      value_f = value->f32_234;
      FUN_5ced_0016635c(value, 0, 0, &frame.slot_78, 0);
      result = frame.slot_78;
      FUN_fcbb_0016635c(value, 0, 0, 0, &frame.slot_78);
      frame.slot_6c = result;
      frame.slot_68 = frame.slot_78;
      FUN_001a8618(scale_f, value_f, value->f32_248, value->f32_24c, value->f32_250, value->f32_254, object2, (Arg0Object_208bd0 *) (value_bytes + 0x268), &frame.slot_6c, &frame.slot_54);
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0);
    }
    else
      if (offset == 3)
    {
      FUN_5ced_0016635c(value, 0, 0, &frame.slot_78, 0);
      result = frame.slot_78;
      FUN_fcbb_0016635c(value, 0, 0, 0, &frame.slot_78);
      frame.slot_74 = result;
      frame.slot_70 = frame.slot_78;
      FUN_001a50b4(object2, (Arg0Object_208bd0 *) (value_bytes + 0x268), gt_fpu_trunc_w(scale_f), &frame.slot_74);
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0);
    }
    else
    {
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0);
    }
    GT_LOAD_FN(Vcall_001ea49c_2, GT_LOAD_P(Vtable_001ea49c_object2, object2->ptr_0)->ptr_114)(object2);
    item_ptr = (void *) (&frame.slot_4c);
    do
    {
      FUN_002579ec(item_ptr);
      word = ((void *) item_ptr) != (&frame.slot_54);
      item_ptr = (LocalView_b07_proj_r2_02_001ea49c_ptr3 *) (((u8 *) item_ptr) + (-4));
    }
    while (word);
  }
  return;
}
