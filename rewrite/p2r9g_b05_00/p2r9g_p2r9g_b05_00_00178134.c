/* GT PSP EBOOT 0x00178134 - leaf helper */
#include "p2r9g_b05_00.h"
u32 p2r9g_p2r9g_b05_00_00178134(Arg0Object_3affee *value, u32 value2, s32 value3, u32 value4)
{
  Frame_00178134 frame;
  u8 state;
  u32 result;
  s32 offset;
  s32 delta;
  LocalView_p2r9g_b05_00_00178134_ptr *object_ptr;
  LocalView_p2r9g_b05_00_00178134_tmp4 *item_ptr;
  GT_PTR32(u32) *aux_ptr;
  u32 call_result;
  u8 *temp_ptr;
  u32 out_value;
  aux_ptr = (void *) (&frame.slot_60);
  if (((value->u8_203 == '\0') || (value->u8_202 == '\0')) || (value3 != 1))
  {
    FUN_001a695c(value4, &frame.slot_48, &frame.slot_44);
    item_ptr = (void *) FUN_001a6c8c(value4);
    if (item_ptr == 0)
    {
      result = 0;
    }
    else
    {
      result = 8;
      if ((item_ptr->u32_138 & 0x20) == 0)
      {
        result = 4;
      }
      offset = FUN_00173904(value, value2, value3, result);
      delta = FUN_001733a8(value, value2, value3);
      result = frame.slot_48;
      if (offset < 0)
      {
        if ((*((s8 *) ((((u8 *) (((void *) value) + (value2 * 2))) + value3) + 0x14a))) != '\0')
        {
          return 0;
        }
        if (delta < 0)
        {
          return 0;
        }
        result = gen_arru32_004da768[(value3 * 8) + delta];
        object_ptr = (void *) FUN_00257c20(0x3c, 4);
        FUN_001d2378(gt_fpu_from_bits(frame.slot_48), gt_fpu_from_bits(frame.slot_44), object_ptr, value4, item_ptr, result, value2 | 0x210, 0);
        temp_ptr = (void *) frame.slot_54;
        GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c5888);
        GT_STORE_P(frame.slot_60 , (void *) object_ptr);
      }
      else
      {
        if ((delta < 0) || (offset == delta))
        {
          result = 0;
          delta = value2 << 1;
        }
        else
        {
          call_result = gen_arru32_004da768[(value3 * 8) + delta];
          out_value = frame.slot_44;
          object_ptr = (void *) FUN_00257c20(0x3c, 4);
          FUN_001d2378(gt_fpu_from_bits(result), gt_fpu_from_bits(out_value), object_ptr, value4, item_ptr, call_result, value2 | 0x210, 0);
          GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c5888);
          GT_STORE_P(frame.slot_58 , (void *) object_ptr);
          thunk_FUN_32e0_00257ab8(frame.slot_4c, &frame.slot_58);
          FUN_0017383c(value, frame.slot_4c);
          FUN_002579ec(frame.slot_4c);
          delta = value2 * 2;
          *((((u8 *) (((void *) value) + delta)) + value3) + 0x14a) = 1;
          result = 1;
        }
        state = *((((u8 *) (((void *) value) + delta)) + value3) + 0x14a);
        if (state == 0)
        {
          return result;
        }
        result = gen_arru32_004da768[(value3 * 8) + offset];
        object_ptr = (void *) FUN_00257c20(0x40, 4);
        temp_ptr = (void *) frame.slot_50;
        FUN_001d2378(gt_fpu_from_bits(frame.slot_48), gt_fpu_from_bits(frame.slot_44), object_ptr, value4, item_ptr, result, value2 | 0x210, 0);
        aux_ptr = (void *) (&frame.slot_5c);
        GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c5758);
        object_ptr->u8_3c = 1 < state;
        GT_STORE_P(frame.slot_5c , (void *) object_ptr);
      }
      thunk_FUN_32e0_00257ab8(temp_ptr, aux_ptr);
      FUN_0017383c(value, temp_ptr);
      FUN_002579ec(temp_ptr);
      FUN_001733bc(value, value2, value3, offset);
      result = 1;
    }
  }
  else
  {
    result = 0;
  }
  return result;
}
