/* GT PSP EBOOT 0x001d8adc - leaf helper */
#include "p2r9g_b07_00.h"
u32 p2r9g_p2r9g_b07_00_001d8adc(u32 value, Arg1Object_0ea082 *value2)
{
  Frame_001d8adc frame;
  LocalView_p2r9g_b07_00_001d8adc_tmp *object_ptr;
  s32 *aux_ptr;
  u32 *temp_ptr;
  u8 *call_ptr;
  LocalView_p2r9g_b07_00_001d8adc_ptr4 *item_ptr;
  u32 offset;
  u32 state;
  object_ptr = (LocalView_p2r9g_b07_00_001d8adc_tmp *) (((u8 *) (((void *) value2) + (((value2->s32_140 << 0x16) >> 0x1f) * (-0xc)))) + 0x110);
  state = (object_ptr->s32_10 - object_ptr->s32_c) >> 4;
  frame.slot_40 = value;
  FUN_00294c1c(&frame.slot_50, state);
  if (state != 0)
  {
    offset = 0;
    object_ptr = (void *) GT_LOAD_P(void, value2->voidptr_140);
    while (1)
    {
      item_ptr = (LocalView_p2r9g_b07_00_001d8adc_ptr4 *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(u8, *((GT_PTR32(u8) *) gt_ptr_from_u32(gt_u32_from_ptr(value2) + (u32) ((s32) (((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x16) >> 0x1f) * (-0xc))) + 0x11c)))) + (u32) (offset * 0x10));
      FUN_00294c1c(frame.slot_4c, 3);
      temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d8adc_1, frame.slot_4c[0])->voidptr_14);
      FUN_00283eec(&frame.slot_54, GenBitsF32(item_ptr->u32_0));
      if (temp_ptr != (&frame.slot_54))
      {
        FUN_70d5_00257ad8(temp_ptr, frame.slot_54);
      }
      FUN_002579ec(&frame.slot_54);
      temp_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d8adc_1, frame.slot_4c[0])->voidptr_14)) + 4);
      FUN_00283eec(&frame.slot_58, GenBitsF32(item_ptr->u32_4));
      if (temp_ptr != (&frame.slot_58))
      {
        FUN_70d5_00257ad8(temp_ptr, frame.slot_58);
      }
      FUN_002579ec(&frame.slot_58);
      temp_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d8adc_1, frame.slot_4c[0])->voidptr_14)) + 8);
      FUN_00283eec(&frame.slot_5c, GenBitsF32(item_ptr->u32_8));
      if (temp_ptr != (&frame.slot_5c))
      {
        FUN_70d5_00257ad8(temp_ptr, frame.slot_5c);
      }
      FUN_002579ec(&frame.slot_5c);
      call_ptr = ((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d8adc_1, frame.slot_4c[0])->voidptr_14)) + 0xc;
      FUN_00283eec(&frame.slot_60, GenBitsF32(item_ptr->u32_c));
      if (((void *) call_ptr) != (&frame.slot_60))
      {
        FUN_70d5_00257ad8(call_ptr, frame.slot_60);
      }
      FUN_002579ec(&frame.slot_60);
      aux_ptr = (offset * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d8adc_2, frame.slot_50)->voidptr_14);
      if (((void *) aux_ptr) != frame.slot_4c)
      {
        FUN_b3b3_00257ad8(aux_ptr, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001d8adc_1, frame.slot_4c[0]));
      }
      offset = offset + 1;
      FUN_002579ec(frame.slot_4c);
      if (state <= offset)
        break;
      object_ptr = (void *) GT_LOAD_P(void, value2->voidptr_140);
    }

  }
  thunk_FUN_6c6e_fix63bfe7_00272abc(frame.slot_40, &frame.slot_50);
  FUN_002579ec(&frame.slot_50);
  return frame.slot_40;
}
