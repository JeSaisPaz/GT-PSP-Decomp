/* GT PSP EBOOT 0x001f73a4 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f73a4(u32 value)
{
  Frame_001f73a4 frame;
  LocalView_b07_proj_03_001f73a4_ptr *object_ptr;
  LocalView_b07_proj_03_001f73a4_tmp *item_ptr;
  s32 offset;
  s32 word;
  object_ptr = FUN_001f5bfc();
  frame.slot_1c = 0;
  frame.slot_18 = 0;
  frame.slot_14 = 0;
  offset = object_ptr->s32_4;
  word = (offset - object_ptr->s32_0) >> 2;
  if (value < ((u32) (word * (-0x55555555))))
  {
    FUN_0040abc0(object_ptr, object_ptr->s32_0 + (value * 0xc), offset);
  }
  else
  {
    fn_str_vector_m_fill_insert_0040a874(object_ptr, offset, value + (word * 0x55555555), &frame.slot_1c);
  }
  FUN_5f3d_003e1888(frame.slot_1c, frame.slot_18, frame.slot_20);
  if (frame.slot_1c != 0)
  {
    FUN_5ca4_00331254(frame.slot_1c);
  }
  item_ptr = FUN_001f5e54();
  FUN_00409d50(item_ptr, item_ptr->u32_8);
  GT_STORE_P(item_ptr->ptr_10 , ((void *) item_ptr) + 4);
  item_ptr->u32_14 = 0;
  GT_STORE_P(item_ptr->ptr_c , ((void *) item_ptr) + 4);
  item_ptr->u32_8 = 0;
  return;
}
