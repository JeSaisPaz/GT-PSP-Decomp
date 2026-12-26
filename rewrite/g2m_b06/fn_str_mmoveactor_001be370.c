/* GT PSP EBOOT 0x001be370 - leaf helper */
#include "g2m_b06.h"
void fn_str_mmoveactor_001be370(u32 value, u32 value2, s32 value3, Arg3Object_f1f486 *value4)
{
  Frame_001be370 frame;
  s32 result;
  LocalView_g2m_b06_001be370_ptr *object_ptr;
  u32 call_result;
  u32 out_value;
  Vtable_001be370_ptr *item_ptr;
  (void) value;
  (void) value2;
  if (2 < value3)
  {
    FUN_001be238(&frame.slot_50, gt_ptr_from_u32(value2));
    FUN_00165244(&frame.slot_4c, value4);
    result = frame.slot_4c;
    if (frame.slot_4c == 0)
    {
      FUN_00257b7c(gen_str_004a2170);
    }
    FUN_0016635c(result, 0, 0, &frame.slot_48, &frame.slot_44);
    out_value = 0x3f800000;
    if (3 < value3)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, value4->ptr_c);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a2138);
        result = gen_data_00000000;
      }
      else
      {
        result = object_ptr->s32_0;
      }
      out_value = gt_fpu_bits(GT_LOAD_FN(Vcall_001be370_1, GT_LOAD_P(Vtable_001be370_ptr, *((GT_PTR32(void) *) (void *) (object_ptr)))->ptr_54)(object_ptr));
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50);
    if (GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50) == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a2164, frame.slot_4c);
    }
    FUN_001bd72c(object_ptr, frame.slot_4c);
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, value4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2138);
      result = gen_data_00000000;
    }
    else
    {
      result = object_ptr->s32_0;
    }
    call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_001be370_1, GT_LOAD_P(Vtable_001be370_ptr, *((GT_PTR32(void) *) (void *) (object_ptr)))->ptr_54)(object_ptr));
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, value4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2138);
    }
    frame.slot_3c = gt_fpu_bits(GT_LOAD_FN(Vcall_001be370_1, GT_LOAD_P(Vtable_001be370_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50);
    frame.slot_38 = frame.slot_48;
    frame.slot_34 = frame.slot_44;
    frame.slot_40 = call_result;
    if (GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50) == 0)
    {
      FUN_00257b7c(gen_str_004a2164);
    }
    FUN_001bd9e8(gt_fpu_from_bits(out_value), object_ptr, &frame.slot_40);
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50);
    if (GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50) == 0)
    {
      FUN_00257b7c(gen_str_004a2164);
    }
    FUN_001bdad4(object_ptr);
    if (GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50) == 0)
    {
      FUN_00257b7c(gen_str_004a2164);
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50)))[0]);
    GT_LOAD_FN(Vcall_001be370_2, item_ptr->ptr_1a8)(GT_LOAD_P(LocalView_g2m_b06_001be370_ptr, frame.slot_50), 1);
    FUN_4202_002579ec(&frame.slot_4c);
    FUN_002579ec(&frame.slot_50);
  }
  return;
}
