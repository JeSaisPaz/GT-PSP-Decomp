/* GT PSP EBOOT 0x001daa00 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001daa00(Arg0Object_c21204 *value, u32 value2)
{
  u8 *value_bytes = (u8 *) value;
  Frame_001daa00 frame;
  LocalView_b07_proj_r2_01_001daa00_tmp *object_ptr;
  s32 offset;
  offset = 0;
  FUN_af41_001696a4(value, value2);
  value->u32_1b8 = 0;
  value->u32_140 = value->u32_140 & 0xffffe3ff;
  value->u32_1bc = 0;
  frame.slot_3c = value->s32_ec;
  object_ptr = ((void *) value) + 0x110;
  while (1)
  {
    frame.slot_38 = *((u32 *) (((void *) object_ptr) + (-32)));
    frame.slot_34 = *((u32 *) (((void *) object_ptr) + (-28)));
    offset = offset + 1;
    *((u32 *) (((void *) object_ptr) + (-36))) = 0;
    *((u32 *) (((void *) object_ptr) + (-32))) = 0;
    *((u32 *) (((void *) object_ptr) + (-28))) = 0;
    FUN_003ecbf0(frame.slot_3c, frame.slot_38, frame.slot_5e);
    if (frame.slot_3c != 0)
    {
      FUN_5ca4_00331254(frame.slot_3c);
    }
    frame.slot_48 = *((s32 *) (((u8 *) object_ptr) + (-0xc)));
    frame.slot_44 = *((u32 *) (((u8 *) object_ptr) + (-8)));
    frame.slot_40 = *((u32 *) (((u8 *) object_ptr) + (-4)));
    *((u32 *) (((u8 *) object_ptr) + (-0xc))) = 0;
    *((u32 *) (((u8 *) object_ptr) + (-8))) = 0;
    *((u32 *) (((u8 *) object_ptr) + (-4))) = 0;
    FUN_003ecbf0(frame.slot_48, frame.slot_44, &frame.slot_5f);
    if (frame.slot_48 != 0)
    {
      FUN_5ca4_00331254(frame.slot_48);
    }
    frame.slot_54 = object_ptr->s32_c;
    frame.slot_50 = object_ptr->u32_10;
    frame.slot_4c = object_ptr->u32_14;
    object_ptr->u32_c = 0;
    object_ptr->u32_10 = 0;
    object_ptr->u32_14 = 0;
    FUN_00402684(frame.slot_54, frame.slot_50, &frame.slot_60);
    if (frame.slot_54 != 0)
    {
      FUN_5ca4_00331254(frame.slot_54);
    }
    if (offset == 2)
      break;
    frame.slot_3c = *((s32 *) (((u8 *) object_ptr) + (-0x18)));
    object_ptr = (LocalView_b07_proj_r2_01_001daa00_tmp *) (((u8 *) object_ptr) + 0xc);
  }

  thunk_FUN_d970_00257ab8(&frame.slot_58, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x138)) != (&frame.slot_58))
  {
    FUN_70d5_00257ad8((Arg0Object_c21204 *) (value_bytes + 0x138), frame.slot_58);
  }
  FUN_002579ec(&frame.slot_58);
  thunk_FUN_d970_00257ab8(&frame.slot_5c, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x13c)) != (&frame.slot_5c))
  {
    FUN_70d5_00257ad8((Arg0Object_c21204 *) (value_bytes + 0x13c), frame.slot_5c);
  }
  return FUN_002579ec(&frame.slot_5c);
}
