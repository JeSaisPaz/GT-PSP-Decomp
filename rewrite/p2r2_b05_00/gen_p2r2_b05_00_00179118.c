/* GT PSP EBOOT 0x00179118 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_00179118(Arg0Object_bdb8c8 *value)
{
  Frame_00179118 frame;
  u8 word;
  float value_f;
  LocalView_p2r2_b05_00_00179118_tmp *object_ptr;
  s32 state;
  s32 status;
  u32 result;
  LocalView_p2r2_b05_00_00179118_ptr *item_ptr;
  u8 mode;
  u32 data_word;
  u32 call_result;
  u32 out_value;
  if (value->u8_1b4 != '\0')
  {
    return;
  }
  value->s32_1b0 = value->s32_1b0 + 1;
  object_ptr = FUN_00173260(value);
  state = FUN_73c9_001a6c8c(object_ptr);
  if (((u8) object_ptr->s8_6e) == '\0')
  {
    return;
  }
  if (state == 0)
  {
    return;
  }
  data_word = object_ptr->u32_70;
  FUN_b23f_001a695c(object_ptr, &frame.slot_4c, frame.slot_48);
  word = 0;
  if ((data_word & 4) != 0)
  {
    status = FUN_00178e9c(value, 0, object_ptr, state);
    word = 1;
    if (status == 0)
    {
      word = 0;
    }
  }
  if ((data_word & 1) != 0)
  {
    status = FUN_001a4ff4(object_ptr);
    if (status == 0)
    {
      result = FUN_014b_00173270(value, 0);
      if ((result & 0x30000) != 0)
      {
        value->u32_1b0 = 0;
      }
      status = FUN_00178698(value, 0, object_ptr, state);
    }
    else
    {
      status = FUN_001a4ffc(object_ptr, 0);
    }
    if (status != 0)
    {
      word = 1;
    }
  }
  FUN_3a7d_001a695c(object_ptr, &frame.slot_44, frame.slot_40);
  if ((((data_word & 0x10) != 0) && (gt_fpu_trunc_w(frame.slot_4c) != gt_fpu_trunc_w(frame.slot_44))) && ((status = FUN_192f_001a6544(object_ptr), (status != 0) || ((status = FUN_ac3c_001a65a0(frame.slot_44, object_ptr), status != 0)))))
  {
    FUN_001bfc04(frame.slot_44, gt_fpu_from_bits(frame.slot_40[0]), frame.slot_50, object_ptr, status);
    FUN_0017383c(value, frame.slot_50);
    FUN_002579ec(frame.slot_50);
    word = 1;
  }
  if ((data_word & 1) == 0)
    goto label_1;
  out_value = FUN_014b_00173270(value, 0);
  value_f = frame.slot_44;
  if (word)
  {
    mode = value->u8_160;
    label_2:
    value->u32_164 = 0;

    if (1 < mode)
      goto label_3;
    mode = 0;
    value->u8_160 = 0;
    label_4:
    if (value->u32_168 < value->u32_164)
    {
      mode = 1;
      value->u8_160 = 1;
    }

  }
  else
  {
    mode = value->u8_160;
    if ((out_value & 0x400000) == 0)
      goto label_2;
    value->s32_164 = value->s32_164 + 1;
    label_3:
    if (mode == 0)
      goto label_4;

  }
  if ((mode == 1) && (value->u32_16c < ((u32) (value->s32_164 - value->s32_168))))
  {
    value->u8_160 = 2;
    call_result = frame.slot_40[0];
    item_ptr = FUN_00257c20(0x40, 4);
    FUN_08b4_001d2378(value_f, gt_fpu_from_bits(call_result), item_ptr, object_ptr, state, 0xffd6, 0x10, 0);
    GT_STORE_P(item_ptr->ptr_0 , gen_tbl_004c5758);
    item_ptr->u8_3c = 0;
    GT_STORE_P(frame.slot_5c , item_ptr);
    thunk_FUN_32e0_00257ab8(frame.slot_54, &frame.slot_5c);
    FUN_0017383c(value, frame.slot_54);
    FUN_002579ec(frame.slot_54);
    mode = value->u8_160;
  }
  if ((mode == 2) && (value->u32_164 < value->u32_168))
  {
    value->u8_160 = 0;
    item_ptr = FUN_00257c20(0x3c, 4);
    FUN_08b4_001d2378(frame.slot_44, gt_fpu_from_bits(frame.slot_40[0]), item_ptr, object_ptr, state, 0xffd6, 0x10, 0);
    GT_STORE_P(item_ptr->ptr_0 , gen_tbl_004c5888);
    GT_STORE_P(frame.slot_60 , item_ptr);
    thunk_FUN_32e0_00257ab8(frame.slot_58, &frame.slot_60);
    FUN_0017383c(value, frame.slot_58);
    FUN_002579ec(frame.slot_58);
  }
  label_1:
  if (word)
  {
    value->u32_1b0 = 0;
  }

  FUN_001ac950(object_ptr);
  return;
}
