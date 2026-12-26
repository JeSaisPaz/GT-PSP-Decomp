/* GT PSP EBOOT 0x001cd720 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001cd720(Arg0Object_d6458e *value, u32 value2)
{
  Frame_001cd720 frame;
  u32 result;
  FUN_00190b6c(value, value2);
  result = FUN_001cbccc(value, value->u32_198);
  value->u32_1a4 = result;
  fn_str_mlistitem_6639_001cbe68(value, value2, 0);
  frame.slot_2c = value->s32_160;
  frame.slot_28 = value->u32_164;
  frame.slot_24 = value->s32_168;
  value->u32_160 = 0;
  value->u32_164 = 0;
  value->u32_168 = 0;
  FUN_003fe614(frame.slot_2c, frame.slot_28, frame.slot_4f);
  if (frame.slot_2c != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)frame.slot_2c), ((frame.slot_24 - frame.slot_2c) >> 2) << 2, 4);
  }
  frame.slot_38 = value->s32_16c;
  frame.slot_34 = value->u32_170;
  frame.slot_30 = value->s32_174;
  value->u32_16c = 0;
  value->u32_170 = 0;
  value->u32_174 = 0;
  FUN_003fe614(frame.slot_38, frame.slot_34, &frame.slot_50);
  if (frame.slot_38 != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)frame.slot_38), ((frame.slot_30 - frame.slot_38) >> 2) << 2, 4);
  }
  thunk_FUN_b4f1_00165188(frame.slot_3c, gen_arrs32_004f2ed8);
  FUN_d690_001c9a4c(value, value2, frame.slot_3c);
  FUN_002579ec(frame.slot_3c);
  thunk_FUN_b4f1_00165188(frame.slot_40, gen_arrs32_004f2ed8);
  FUN_001c9df8(value, value2, frame.slot_40);
  FUN_002579ec(frame.slot_40);
  thunk_FUN_b4f1_00165188(&frame.slot_44, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x17c) != (&frame.slot_44))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x17c, frame.slot_44);
  }
  FUN_002579ec(&frame.slot_44);
  thunk_FUN_b4f1_00165188(&frame.slot_48, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x180) != (&frame.slot_48))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x180, frame.slot_48);
  }
  FUN_002579ec(&frame.slot_48);
  thunk_FUN_b4f1_00165188(&frame.slot_4c, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x184) != (&frame.slot_4c))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x184, frame.slot_4c);
  }
  return FUN_002579ec(&frame.slot_4c);
}
