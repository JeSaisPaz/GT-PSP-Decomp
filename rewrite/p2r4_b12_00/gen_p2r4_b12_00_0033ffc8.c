/* GT PSP EBOOT 0x0033ffc8 - leaf helper */
#include "p2r4_b12_00.h"
void gen_p2r4_b12_00_0033ffc8(Arg0Object_9cf868 *object, u32 value2, u32 value3, Arg3Object_9ca195 *value4, s32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_0033ffc8 frame;
  s8 *aux_ptr;
  LocalView_p2r4_b12_00_0033ffc8_ptr2 *object_ptr;
  s32 offset;
  s32 *temp_ptr;
  LocalView_p2r4_b12_00_0033ffc8_ptr4 *item_ptr;
  LocalView_p2r4_b12_00_0033ffc8_ptr5 *node_ptr;
  (void) value3;
  (void) value6;
  if (value5 != 0x10)
  {
    return;
  }
  object_ptr = FUN_0033b098(((void *) object) + 0x8dc, value2, value7, value8);
  if (object_ptr == 0)
  {
    return;
  }
  object_ptr->u8_5 = 1;
  frame.slot_38 = GT_LOAD_FN(Vcall_0033ffc8_1, GT_LOAD_P(Vtable_0033ffc8_object, object->ptr_0)->ptr_8c)(object, 0);
  frame.slot_40 = value4->s32_8;
  frame.slot_3c = value4->s32_c;
  frame.slot_30 = ((u32) frame.slot_38) - frame.slot_40;
  frame.slot_2c = (((s32) (((u64) frame.slot_38) >> 0x20)) - frame.slot_3c) - ((u32) (((u32) frame.slot_38) < frame.slot_30));
  frame.slot_28 = 1;
  frame.slot_48 = 0;
  frame.slot_44 = 0;
  frame.slot_24 = 0;
  FUN_0033c950(object, object_ptr, 0x2713, &frame.slot_48, 0x28, 1);
  if (object->s32_8d4 != 0)
  {
    offset = 0;
    temp_ptr = ((void *) object) + 0x454;
    if (((s8) object->u8_854) == '\0')
    {
      do
      {
        offset = offset + 1;
        if (object->s32_8d4 == offset)
          goto label_1;
        aux_ptr = (void *) (((u8 *) temp_ptr) + 0x401);
        temp_ptr = (s32 *) (((u8 *) temp_ptr) + 1);
      }
      while ((*aux_ptr) == '\0');
      if (offset < 0)
        goto label_1;
      offset = offset * 4;
    }
    else
    {
      offset = 0;
    }
    node_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) (((void *) object) + 0x454)) + offset))));
    if (node_ptr != 0)
    {
      item_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033ffc8_ptr4, node_ptr->ptr_0);
      do
      {
        if (item_ptr == 0)
        {
          label_2:
          node_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033ffc8_ptr5, node_ptr->ptr_8);

        }
        else
        {
          offset = FUN_0033a6e8(item_ptr);
          if (offset == 0)
            goto label_2;
          FUN_90ea_0033ee74(object, (s32) item_ptr->s16_0, (s32) item_ptr->s16_28, (s32) item_ptr->s16_16, item_ptr->u32_18, item_ptr->u32_1c, gt_ptr_from_u32(item_ptr->u32_4), (s8) item_ptr->s16_8, object_ptr->u16_0);
          node_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033ffc8_ptr5, node_ptr->ptr_8);
        }
        if (node_ptr == 0)
          break;
        item_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033ffc8_ptr4, node_ptr->ptr_0);
      }
      while (1);
    }
  }
  label_1:
  frame.slot_60 = 0;

  frame.slot_5c = 0;
  frame.slot_4c = 0;
  frame.slot_50 = (u32) object_ptr->u16_0;
  frame.slot_58 = object_ptr->u32_38;
  frame.slot_54 = object_ptr->u32_3c;
  FUN_83fe_0033ea90(object, 0x4e26, &frame.slot_60, 0x18, 0, 1, object_ptr->u32_38, object_ptr->u32_3c);
  return;
}
