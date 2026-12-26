/* GT PSP EBOOT 0x001f6fd4 - leaf helper */
#include "p2r4_b07_00.h"
void gen_p2r4_b07_00_001f6fd4(s32 value, void *value2, Arg2Object_9d3597 *value3)
{
  Frame_001f6fd4 frame;
  LocalView_p2r4_b07_00_001f6fd4_ptr *object_ptr;
  void *aux_ptr;
  s32 offset;
  u32 delta;
  Arg2Object_9d3597 *item_ptr;
  u64 result;
  s32 state;
  object_ptr = FUN_001f5bfc();
  object_ptr = (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (value * 0xc));
  frame.slot_60 = 0xffffffff;
  frame.slot_70 = 0x3f800000;
  frame.slot_64 = 0x3f800000;
  frame.slot_68 = 0x3f800000;
  frame.slot_6c = 0x3f800000;
  offset = object_ptr->s32_4;
  delta = (offset - object_ptr->s32_0) >> 5;
  if (delta < 2)
  {
    fn_str_vector_m_fill_insert_0040a3b8(object_ptr, offset, 1 - delta, &frame.slot_70);
  }
  else
  {
    FUN_00409bbc(object_ptr, object_ptr->s32_0 + 0x20, offset);
  }
  object_ptr = FUN_001f5bfc();
  item_ptr = (void *) (GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (value * 0xc)))));
  FUN_0016018c(frame.slot_50, value3);
  frame.slot_40 = value3->u32_10;
  if (((void *) item_ptr) != frame.slot_50)
  {
    FUN_001601c4(item_ptr, frame.slot_50);
    item_ptr->u32_10 = frame.slot_40;
  }
  aux_ptr = FUN_001f5e54();
  FUN_422e_00384f44(&frame.slot_84, value2);
  frame.slot_80 = value;
  result = FUN_00409ef8(aux_ptr, &frame.slot_84);
  frame.slot_8c = (u32) result;
  frame.slot_2c = (((u32) frame.slot_2c) & 4294967040u) | ((((u32) ((u8) (((u64) result) >> 0x20))) & 255) << 0);
  frame.slot_88 = (u8) frame.slot_2c;
  if (((GT_LOAD_P(u8, frame.slot_84) + (-0xc)) != gen_arru8_00570fd0) && ((frame.slot_30 = frame.slot_8c, frame.slot_2c = (s32) (((u64) result) >> 0x20), state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_84) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_84) + (-0xc), frame.slot_90);
  }
  return;
}
