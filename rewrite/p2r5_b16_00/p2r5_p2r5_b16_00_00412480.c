/* GT PSP EBOOT 0x00412480 - leaf helper */
#include "p2r5_b16_00.h"
#include "../include/gt_fpu.h"
void p2r5_p2r5_b16_00_00412480(void *value, s32 value2, s32 value3, Arg3Object_3ee705 *object4, u32 value5)
{
  u8 *object4_bytes = (u8 *) object4;
  s32 state;
  float value_f;
  LocalView_p2r5_b16_00_00412480_ptr4 *object_ptr;
  LocalView_p2r5_b16_00_00412480_ptr2 *item_ptr;
  LocalView_p2r5_b16_00_00412480_ptr3 *node_ptr;
  LocalView_p2r5_b16_00_00412480_ptr4 *record_ptr;
  s32 status;
  float scale_f;
  float ratio_f;
  if (value3 < value2)
  {
    do
    {
      status = (value2 + (-1)) / 2;
      record_ptr = value + (status * 0x2c);
      state = FUN_00211d54(value5, record_ptr, object4);
      object_ptr = (value2 * 0x2c) + value;
      node_ptr = (void *) (&record_ptr->u32_8);
      if (state == 0)
      {
        item_ptr = (void *) (&object_ptr->u32_18);
        node_ptr = (void *) (&object_ptr->u32_8);
        record_ptr = object_ptr;
        break;
      }
      value_f = GenBitsF32((u32) record_ptr->u32_4);
      object_ptr->u32_0 = record_ptr->u32_0;
      object_ptr->u32_4 = gt_fpu_bits(value_f);
      if (((void *) (&object_ptr->u32_8)) != node_ptr)
      {
        scale_f = GenBitsF32((u32) record_ptr->u32_8);
        ratio_f = GenBitsF32((u32) record_ptr->u32_10);
        value_f = GenBitsF32((u32) record_ptr->u32_14);
        object_ptr->u32_c = record_ptr->u32_c;
        object_ptr->u32_14 = gt_fpu_bits(value_f);
        object_ptr->u32_10 = gt_fpu_bits(ratio_f);
        object_ptr->u32_8 = gt_fpu_bits(scale_f);
      }
      item_ptr = (void *) (&record_ptr->f32_18);
      if (((void *) (&object_ptr->u32_18)) == item_ptr)
      {
        value_f = record_ptr->f32_28;
      }
      else
      {
        scale_f = record_ptr->f32_18;
        ratio_f = GenBitsF32((u32) record_ptr->u32_20);
        value_f = GenBitsF32((u32) record_ptr->u32_24);
        object_ptr->u32_1c = record_ptr->u32_1c;
        object_ptr->u32_24 = gt_fpu_bits(value_f);
        object_ptr->u32_20 = gt_fpu_bits(ratio_f);
        object_ptr->u32_18 = gt_fpu_bits(scale_f);
        value_f = record_ptr->f32_28;
      }
      object_ptr->u32_28 = gt_fpu_bits(value_f);
      value2 = status;
    }
    while (value3 < status);
  }
  else
  {
    record_ptr = (value2 * 0x2c) + value;
    item_ptr = (LocalView_p2r5_b16_00_00412480_ptr2 *) (((u8 *) record_ptr) + 24);
    node_ptr = (LocalView_p2r5_b16_00_00412480_ptr3 *) (((u8 *) record_ptr) + 8);
  }
  value_f = GenBitsF32((u32) object4->u32_4);
  record_ptr->u32_0 = object4->u32_0;
  record_ptr->u32_4 = gt_fpu_bits(value_f);
  if (((void *) node_ptr) != ((Arg3Object_3ee705 *) (object4_bytes + 8)))
  {
    value_f = object4->f32_8;
    ratio_f = object4->f32_c;
    scale_f = object4->f32_10;
    node_ptr->f32_c = object4->f32_14;
    node_ptr->f32_0 = value_f;
    node_ptr->f32_4 = ratio_f;
    node_ptr->f32_8 = scale_f;
  }
  if (((void *) item_ptr) == ((Arg3Object_3ee705 *) (object4_bytes + 24)))
  {
    value_f = GenBitsF32((u32) object4->u32_28);
  }
  else
  {
    value_f = object4->f32_18;
    ratio_f = GenBitsF32((u32) object4->u32_1c);
    scale_f = GenBitsF32((u32) object4->u32_20);
    item_ptr->u32_c = object4->u32_24;
    record_ptr->f32_18 = value_f;
    item_ptr->f32_4 = ratio_f;
    item_ptr->f32_8 = scale_f;
    value_f = GenBitsF32((u32) object4->u32_28);
  }
  record_ptr->f32_28 = value_f;
  return;
}
