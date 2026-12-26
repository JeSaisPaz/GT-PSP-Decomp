/* GT PSP EBOOT 0x0010beb0 - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_0010beb0(float value, Arg1Object_a91f3c *value2, void *value3, Arg3Object_ad3a56 *object4)
{
  Frame_0010beb0 frame;
  s8 offset;
  s8 word;
  void *aux_ptr;
  void *temp_ptr;
  u32 data_word;
  float value_f;
  s32 state;
  void *call_ptr;
  void *data_ptr;
  aux_ptr = (void *) GT_LOAD_FN(Vcall_0010beb0_1, GT_LOAD_P(Vtable_0010beb0_object4, object4->ptr_0)->ptr_24)(object4, value3, object4, value);
  call_ptr = GT_LOAD_P(void, value2->voidptr_80);
  GT_STORE_P(value2->ptr_80 , aux_ptr);
  if (value2->s8_28 < '\0')
  {
    value2->u8_28 = 0;
  }
  else
  {
    GT_STORE_P(frame.slot_50 , &value2->u32_70);
    if (aux_ptr == call_ptr)
    {
      (void) aux_ptr;
      goto label_1;
    }
  }
  GT_STORE_P(frame.slot_50 , &value2->u32_70);
  value2->u32_58 = value2->u32_30;
  value2->u32_5c = value2->u32_34;
  word = -1;
  value2->u32_60 = value2->u32_38;
  value2->u32_64 = value2->u32_3c;
  value2->u32_68 = value2->u32_40;
  value2->u32_6c = value2->u32_44;
  value2->u32_70 = value2->u32_48;
  value2->u32_74 = value2->u32_4c;
  value2->u32_78 = value2->u32_50;
  value2->u32_7c = value2->u32_54;
  offset = '\x01' - value2->s8_28;
  value2->s8_28 = offset;
  if (value2->s8_2a != '\0')
  {
    word = '\x01' - offset;
  }
  value2->s8_29 = word;
  value2->u32_c = 0x3f800000;
  value2->u32_8 = GenBitsF32((u32) 0);
  state = GT_LOAD_FN(Vcall_0010beb0_2, GT_LOAD_P(Vtable_0010beb0_object4, object4->ptr_0)->ptr_60)(object4);
  data_word = 0x40000000;
  if (state == 4)
  {
    value2->u32_14 = 0x40000000;
  }
  else
  {
    data_word = 0x41200000;
    value2->u32_14 = 0x41200000;
  }
  value2->u32_10 = data_word;
  FUN_002b4720(value3, 0);
  (void) state;
  label_1:
  data_ptr = &value2->u32_58;

  GT_LOAD_FN(Vcall_0010beb0_3, GT_LOAD_P(Vtable_0010beb0_object4, object4->ptr_0)->ptr_10)(object4, &frame.slot_74);
  value2->u32_30 = frame.slot_74;
  value2->u32_34 = frame.slot_70;
  value2->u32_38 = frame.slot_6c;
  GT_LOAD_FN(Vcall_0010beb0_3, GT_LOAD_P(Vtable_0010beb0_object4, object4->ptr_0)->ptr_14)(object4, &frame.slot_68);
  value2->u32_48 = frame.slot_68;
  value2->u32_54 = frame.slot_5c;
  value2->u32_4c = frame.slot_64;
  value2->u32_50 = frame.slot_60;
  GT_LOAD_FN(Vcall_0010beb0_3, GT_LOAD_P(Vtable_0010beb0_object4, object4->ptr_0)->ptr_18)(object4, &frame.slot_74);
  value2->u32_3c = frame.slot_74;
  value2->u32_40 = frame.slot_70;
  value2->u32_44 = frame.slot_6c;
  value2->u8_2a = 1;
  FUN_002b4a28(value3, (s32) value2->s8_28, &value2->u32_30);
  FUN_002b4930(value3, (s32) value2->s8_28, &value2->u32_48);
  FUN_002b4a04(value3, (s32) value2->s8_28, &value2->u32_3c);
  frame.slot_80 = value2->u32_64;
  frame.slot_7c = value2->u32_68;
  frame.slot_78 = value2->u32_6c;
  FUN_c667_003465e8(value, &frame.slot_80);
  FUN_00346a34(data_ptr, data_ptr, &frame.slot_80);
  FUN_002b4a28(value3, 1 - value2->s8_28, data_ptr);
  FUN_002b4930(value3, 1 - value2->s8_28, GT_LOAD_P(void, frame.slot_50));
  FUN_ec86_002b4a04(value3, 1 - value2->s8_28, (Arg1Object_a91f3c *) (((u8 *) value2) + 100));
  FUN_002b497c(gt_fpu_from_bits(value2->u32_8), value3, (s32) value2->s8_28, 0);
  value_f = 0.0f;
  if ((-1) < value2->s8_29)
  {
    value_f = GenSubF(1.0f, value2->f32_8);
  }
  FUN_bd1b_002b497c(value_f, value3, 1 - value2->s8_28, 1);
  return;
}
