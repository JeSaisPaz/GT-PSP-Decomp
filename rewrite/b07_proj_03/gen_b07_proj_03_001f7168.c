/* GT PSP EBOOT 0x001f7168 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f7168(Arg0Object_c58012 *object, u32 value2)
{
  Frame_001f7168 frame;
  LocalView_b07_proj_03_001f7168_tmp *object_ptr;
  u32 offset;
  LocalView_b07_proj_03_001f7168_tmp *item_ptr;
  s32 delta;
  s32 distance;
  frame.slot_40 = 0x3f800000;
  offset = (object->s32_4 - object->s32_0) >> 5;
  frame.slot_30 = 0xffffffff;
  frame.slot_34 = 0x3f800000;
  frame.slot_38 = 0x3f800000;
  frame.slot_3c = 0x3f800000;
  if (value2 < offset)
  {
    FUN_f4d7_00409bbc(object, object->s32_0 + (value2 * 0x20), gt_ptr_from_u32(*((u32 *) (((u8 *) object) + 0x4))));
  }
  else
  {
    fn_str_vector_m_fill_insert_50e6_0040a3b8(object, object->s32_4, value2 - offset, &frame.slot_40);
  }
  if ((offset == 1) && (1 < ((s32) value2)))
  {
    delta = 1;
    item_ptr = GT_LOAD_P(void, object->voidptr_0);
    while (1)
    {
      distance = delta * 0x20;
      delta = delta + 1;
      object_ptr = (void *) ((u8 *) item_ptr + distance);
      if (object_ptr != item_ptr)
      {
        FUN_001601c4(object_ptr, item_ptr);
        object_ptr->u32_10 = item_ptr->u32_10;
      }
      if (((s32) value2) <= delta)
        break;
      item_ptr = GT_LOAD_P(void, object->voidptr_0);
    }

  }
  return;
}
