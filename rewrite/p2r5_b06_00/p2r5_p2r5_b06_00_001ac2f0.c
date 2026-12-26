/* GT PSP EBOOT 0x001ac2f0 - leaf helper */
#include "p2r5_b06_00.h"
u32 p2r5_p2r5_b06_00_001ac2f0(float value_float, Arg1Object_885e4a *value2)
{
  u32 value = gt_fpu_bits(value_float);
  Frame_001ac2f0 frame;
  s8 state;
  u8 word;
  LocalView_p2r5_b06_00_001ac2f0_tmp *object_ptr;
  LocalView_p2r5_b06_00_001ac2f0_tmp2 *item_ptr;
  void *aux_ptr;
  u32 *temp_ptr;
  u32 result;
  u32 data_word;
  u32 *call_ptr;
  void *data_ptr;
  value2->u32_110 = value;
  data_ptr = FUN_0033053c(gen_arru8_004f0a7c);
  if (data_ptr == 0)
  {
    state = value2->s8_6d;
  }
  else
  {
    if (value2->s8_3c != '\0')
    {
      value2->u8_3c = 0;
      data_ptr = FUN_91c7_001a6c8c(value2);
      FUN_003304e0(gen_arru8_004f0a54);
      if (((void *) (&value2->voidptr_24)) != (((void *) value2) + 0x18))
      {
        FUN_003f7b38(((u8 *) value2) + 0x24, ((u8 *) value2) + 0x18);
      }
      FUN_0033057c(gen_arru8_004f0a54);
      item_ptr = FUN_91c7_001a6c8c(value2);
      if (data_ptr != item_ptr)
      {
        object_ptr = GT_LOAD_P(void, value2->voidptr_14);
        result = FUN_001d1b30();
        FUN_00177b18(object_ptr, result);
        object_ptr->u32_1b0 = 0;
        data_word = value2->u32_70;
        if ((data_word & 1) != 0)
        {
          FUN_00173390(object_ptr, 0);
        }
        if ((data_word & 2) != 0)
        {
          FUN_00173390(object_ptr, 1);
        }
        if (item_ptr != 0)
        {
          word = ((u8) ((item_ptr->u32_138 & 0xff) >> 7)) ^ 1;
          value2->u8_f8 = word;
          value2->u8_f9 = word;
          if (item_ptr->s32_120 == 1)
          {
            FUN_001ab5e8(value2, 0);
          }
          else
            if (item_ptr->s32_120 == 2)
          {
            FUN_001ab5e8(value2, 1);
          }
        }
        FUN_001abf3c(value2, 0);
        FUN_001ac284(value2, 0);
        FUN_001ac0bc(value2);
      }
    }
    FUN_0033057c(gen_arru8_004f0a7c);
    state = value2->s8_6d;
  }
  if (state == '\0')
  {
    call_ptr = GT_LOAD_P(void, value2->voidptr_28);
    for (temp_ptr = GT_LOAD_P(void, value2->voidptr_24); temp_ptr != call_ptr; temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4))
    {
      FUN_001a4978(value2, *temp_ptr);
    }

  }
  data_ptr = FUN_001a70c8(value2);
  if (data_ptr != 0)
  {
    item_ptr = FUN_001b94dc(data_ptr);
    aux_ptr = FUN_91c7_001a6c8c(value2);
    if (item_ptr != aux_ptr)
    {
      result = value2->u32_14;
      FUN_00207e48(frame.slot_30, value2, data_ptr);
      FUN_3d38_0017383c(result, frame.slot_30);
      FUN_002579ec(frame.slot_30);
      FUN_001a7114(value2, 0);
    }
  }
  return FUN_001a7274(value2);
}
