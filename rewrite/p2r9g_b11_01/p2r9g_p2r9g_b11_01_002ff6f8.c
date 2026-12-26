/* GT PSP EBOOT 0x002ff6f8 - leaf helper */
#include "p2r9g_b11_01.h"
#include "../include/gt_fpu.h"
s32 p2r9g_p2r9g_b11_01_002ff6f8(Arg0Object_1110f1 *value, u32 value2, u32 value3, u32 value4, float *object5, s32 value6, u32 *object7)
{
  Frame_002ff6f8 frame;
  u32 result;
  u32 word;
  u32 call_result;
  LocalView_p2r9g_b11_01_002ff6f8_ptr *object_ptr;
  LocalView_p2r9g_b11_01_002ff6f8_ptr2 *item_ptr;
  s32 offset;
  float value_f;
  u32 data_word;
  float scale_f;
  u64 out_value;
  item_ptr = (void *) (&value->u8_1c0);
  frame.slot_5c = value2;
  GT_STORE_P(frame.slot_58 , (void *) object5);
  frame.slot_54 = value6;
  GT_STORE_P(frame.slot_50 , (void *) object7);
  if (((value->u32_1fc & 0x3fffffff) >> 0x19) == 0)
  {
    data_word = 0;
    scale_f = 3.4028235e+38f;
    frame.slot_60 = -1;
  }
  else
  {
    data_word = 0;
    offset = 0;
    frame.slot_60 = -1;
    scale_f = 3.4028235e+38f;
    do
    {
      call_result = FUN_00441d8c(((void *) value) + (((u32) item_ptr->u8_0) * 0x10));
      result = FUN_00441d8c(((void *) value) + (((u32) item_ptr->u8_1) * 0x10));
      out_value = FUN_3a4e_003a8270(result, call_result);
      frame.slot_cc = out_value;
      frame.slot_70 = out_value;
      FUN_003a8428(frame.slot_b8, (s32) out_value, (s32) (((u64) out_value) >> 0x20));
      FUN_002ff448(call_result, frame.slot_b8, value3, value4, &frame.slot_fc, &frame.slot_f8);
      out_value = FUN_2f08_00441ea8(gt_fpu_from_bits(frame.slot_fc), frame.slot_b8);
      frame.slot_dc = out_value;
      frame.slot_70 = out_value;
      out_value = FUN_004458a0(call_result, &frame.slot_dc);
      object_ptr = (LocalView_p2r9g_b11_01_002ff6f8_ptr *) ((__INTPTR_TYPE__) (((u64) out_value) >> 0x20));
      frame.slot_d4 = out_value;
      frame.slot_70 = out_value;
      FUN_585e_003b7ecc(frame.slot_88, GT_LOAD_P(void, object_ptr->voidptr_0), ((void *) object_ptr) + 4);
      FUN_56fb_003aa2fc(frame.slot_ac, (u32) frame.slot_d4, frame.slot_88);
      out_value = FUN_3a4e_00441ea8(gt_fpu_from_bits(frame.slot_f8), value4);
      frame.slot_ec = out_value;
      frame.slot_70 = out_value;
      out_value = FUN_004458a0(value3, &frame.slot_ec);
      object_ptr = (LocalView_p2r9g_b11_01_002ff6f8_ptr *) ((__INTPTR_TYPE__) (((u64) out_value) >> 0x20));
      frame.slot_e4 = out_value;
      frame.slot_70 = out_value;
      FUN_585e_003b7ecc(frame.slot_88, GT_LOAD_P(void, object_ptr->voidptr_0), ((void *) object_ptr) + 4);
      FUN_56fb_003aa2fc(frame.slot_a0, (u32) frame.slot_e4, frame.slot_88);
      out_value = FUN_003a8270(frame.slot_ac, frame.slot_a0);
      frame.slot_f4 = out_value;
      frame.slot_70 = out_value;
      FUN_003a8428(&frame.slot_94, (s32) out_value, (s32) (((u64) out_value) >> 0x20));
      value_f = (float) thunk_FUN_3e18_fix07062a_003b7ec4(frame.slot_5c, &frame.slot_94);
      if (0.0f < value_f)
      {
        value_f = (float) thunk_FUN_3e18_003b7ec4(&frame.slot_94, &frame.slot_94);
        if (value_f < scale_f)
        {
          frame.slot_c4 = frame.slot_94;
          frame.slot_c0 = frame.slot_90;
          frame.slot_bc = frame.slot_8c;
          data_word = frame.slot_f8;
          scale_f = value_f;
          frame.slot_60 = offset;
          goto label_1;
        }
        word = value->u32_1fc;
      }
      else
      {
        label_1:
        word = value->u32_1fc;

      }
      offset = offset + 1;
      item_ptr = ((void *) item_ptr) + 2;
    }
    while (offset < ((s32) ((word & 0x3fffffff) >> 0x19)));
    if (scale_f == 0.0f)
    {
      return -1;
    }
  }
  if (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002ff6f8_1, frame.slot_58) != 0)
  {
    GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002ff6f8_1, frame.slot_58)->u32_0 = gt_fpu_bits(GenSqrtF(scale_f));
  }
  if (frame.slot_54 != 0)
  {
    call_result = FUN_003b7e8c(&frame.slot_c4);
    FUN_0670_003b7ef8(frame.slot_54, call_result);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002ff6f8_1, frame.slot_50) != 0)
  {
    GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002ff6f8_1, frame.slot_50)->u32_0 = data_word;
  }
  return frame.slot_60;
}
