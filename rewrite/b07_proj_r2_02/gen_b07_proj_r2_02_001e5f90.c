/* GT PSP EBOOT 0x001e5f90 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e5f90(Arg0Object_bbd093 *value, u32 value2)
{
  Frame_001e5f90 frame;
  s32 state;
  u32 *aux_ptr;
  FUN_00190b6c(value, value2);
  value->u32_1a8 = value->u32_19c;
  fn_str_mlistitem_4f4e_001e4408(value, value2, 0, 0);
  frame.slot_38 = value->s32_168;
  frame.slot_34 = value->u32_16c;
  frame.slot_30 = value->s32_170;
  value->u32_168 = 0;
  value->u32_16c = 0;
  value->u32_170 = 0;
  FUN_003fe614(frame.slot_38, frame.slot_34, frame.slot_5e);
  if (frame.slot_38 != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)frame.slot_38), ((frame.slot_30 - frame.slot_38) >> 2) << 2, 4);
  }
  frame.slot_44 = value->s32_174;
  frame.slot_40 = value->u32_178;
  frame.slot_3c = value->s32_17c;
  value->u32_174 = 0;
  value->u32_178 = 0;
  value->u32_17c = 0;
  FUN_003fe614(frame.slot_44, frame.slot_40, &frame.slot_5f);
  if (frame.slot_44 != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)frame.slot_44), ((frame.slot_3c - frame.slot_44) >> 2) << 2, 4);
  }
  thunk_FUN_b4f1_00165188(frame.slot_48, gen_arrs32_004f2ed8);
  FUN_d690_001e1e90(value, value2, frame.slot_48);
  FUN_002579ec(frame.slot_48);
  thunk_FUN_b4f1_00165188(frame.slot_4c, gen_arrs32_004f2ed8);
  FUN_001e2218(value, value2, frame.slot_4c);
  FUN_002579ec(frame.slot_4c);
  thunk_FUN_b4f1_00165188(&frame.slot_50, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x184) != (&frame.slot_50))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x184, frame.slot_50);
  }
  FUN_002579ec(&frame.slot_50);
  thunk_FUN_b4f1_00165188(&frame.slot_54, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x188) != (&frame.slot_54))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x188, frame.slot_54);
  }
  FUN_002579ec(&frame.slot_54);
  thunk_FUN_b4f1_00165188(&frame.slot_58, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x18c) != (&frame.slot_58))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x18c, frame.slot_58);
  }
  FUN_002579ec(&frame.slot_58);
  GT_STORE_P(frame.slot_5c , gen_arru8_00570fdc);
  FUN_6c6e_003eaf60(&frame.slot_5c, (Arg0Object_bbd093 *) (((u8 *) value) + 0x1e0));
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_5c) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_5c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_60);
  }
  return;
}
