/* GT PSP EBOOT 0x002e4fac - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002e4fac(float fvalue, Arg1Object_1335ac *value2)
{
  Frame_002e4fac frame;
  LocalView_p2_b11_00_002e4fac_tmp *object_ptr;
  float value_f;
  u16 word;
  u32 result;
  s32 state;
  void *aux_ptr;
  void *temp_ptr;
  s16 *call_ptr;
  s32 value;
  float scale_f;
  value_f = gen_data_004b214c;
  value = value2->s32_98;
  call_ptr = (void *) (((u8 *) GT_LOAD_P(void, value2->voidptr_10)) + 0x70);
  aux_ptr = 0;
  if ((-1) < GT_LOAD_P(LocalView_p2_b11_00_NestedView_002e4fac_1, value2->ptr_1c)->s32_8)
  {
    aux_ptr = GT_LOAD_P(LocalView_p2_b11_00_NestedView_002e4fac_1, value2->ptr_1c);
  }
  frame.slot_50 = value2->s32_9c;
  while (object_ptr = aux_ptr, object_ptr != 0)
  {
    temp_ptr = &object_ptr->s16_5c;
    aux_ptr = 0;
    if ((-1) < GT_LOAD_P(LocalView_p2_b11_00_NestedView_002e4fac_1, object_ptr->ptr_4)->s32_8)
    {
      aux_ptr = GT_LOAD_P(LocalView_p2_b11_00_NestedView_002e4fac_1, object_ptr->ptr_4);
    }
    result = FUN_002e4eac(object_ptr);
    if ((result & 0x11) == 1)
    {
      value2->u32_c = value2->u32_c | (result & 0x160);
      scale_f = fvalue;
      if ((object_ptr->u16_5e & 0x400) != 0)
      {
        scale_f = GenMulF(GenMulF(fvalue, gt_fpu_cvt_s_w((s32) object_ptr->s16_70)), value_f);
      }
      FUN_002e46f8(scale_f, ((void *) object_ptr) + 0x14);
      FUN_002e47f8(scale_f, temp_ptr, ((void *) object_ptr) + 0xa8);
      result = (u32) object_ptr->s8_b;
      if (((((*call_ptr) != 0) || (object_ptr->s16_5c != 0)) || (((value >> (result & 0x1f)) & 1U) != 0)) || ((((frame.slot_50 >> (result & 0x1f)) & 1U) != 0) || ((state = FUN_002e47c4(temp_ptr, call_ptr), state != 0))))
      {
        frame.slot_70 = 0;
        frame.slot_6e = 0;
        FUN_002d4e24(&frame.slot_70, call_ptr);
        FUN_002d4e84(&frame.slot_70, temp_ptr);
        FUN_002e4874(&frame.slot_70, temp_ptr, ((void *) object_ptr) + 0xa8);
        word = frame.slot_70;
        if (((frame.slot_70 & 0x10fc) != 0) || (((value >> (result & 0x1f)) & 1U) != 0))
        {
          FUN_002e4a1c(object_ptr, &frame.slot_70);
        }
        if (((word & 0xb00) == 0) && (((frame.slot_50 >> (result & 0x1f)) & 1U) == 0))
        {
          object_ptr->u16_5c = 0;
        }
        else
        {
          FUN_002e4d50(object_ptr, &frame.slot_70);
          object_ptr->u16_5c = 0;
        }
      }
    }
    else
    {
      FUN_002e340c(object_ptr);
    }
  }

  return;
}
