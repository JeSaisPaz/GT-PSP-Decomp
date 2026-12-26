/* GT PSP EBOOT 0x001f748c - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f748c(s32 value, void *value2, void *value3)
{
  Frame_001f748c frame;
  LocalView_b07_proj_03_001f748c_ptr *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  u64 result;
  void *call_ptr;
  s32 state;
  object_ptr = FUN_001f5bfc();
  call_ptr = ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (value * 0xc);
  if (call_ptr != value3)
  {
    FUN_f217_0040a654(call_ptr, value3);
  }
  aux_ptr = FUN_001f5e54();
  FUN_422e_00384f44(&frame.slot_44, value2);
  frame.slot_40 = value;
  result = FUN_00409ef8(aux_ptr, &frame.slot_44);
  frame.slot_4c = (u32) result;
  frame.slot_2c = (((u32) frame.slot_2c) & 4294967040u) | ((((u32) ((u8) (((u64) result) >> 0x20))) & 255) << 0);
  frame.slot_48 = (u8) frame.slot_2c;
  if (((GT_LOAD_P(u8, frame.slot_44) + (-0xc)) != gen_arru8_00570fd0) && ((frame.slot_30 = frame.slot_4c, frame.slot_2c = (s32) (((u64) result) >> 0x20), state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_44) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_44) + (-0xc), frame.slot_50);
  }
  return;
}
