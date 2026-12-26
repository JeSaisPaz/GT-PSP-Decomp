/* GT PSP EBOOT 0x0038e850 - leaf helper */
#include "p2r5_b14_00.h"
void p2r5_p2r5_b14_00_0038e850(void *value, s32 value2, s32 value3, Arg3Object_c4ea9f *object4)
{
  Frame_0038e850 frame;
  LocalView_p2r5_b14_00_0038e850_ptr *object_ptr;
  LocalView_p2r5_b14_00_0038e850_fval2 *item_ptr;
  LocalView_p2r5_b14_00_0038e850_ptr *node_ptr;
  LocalView_p2r5_b14_00_0038e850_fval2 *record_ptr;
  float value_f;
  s32 offset;
  u32 word;
  s32 delta;
  s32 result;
  float scale_f;
  frame.slot_1c = object4->u32_4;
  frame.slot_20 = object4->f32_0;
  delta = (value2 * 2) + 2;
  offset = value2;
  if (delta < value3)
  {
    result = value2;
    do
    {
      offset = delta;
      delta = offset + (-1);
      record_ptr = (delta * 8) + value;
      item_ptr = (offset * 8) + value;
      if (record_ptr->f32_0 <= item_ptr->f32_0)
      {
        if (record_ptr->f32_0 < item_ptr->f32_0)
        {
          scale_f = item_ptr->f32_4;
        }
        else
        {
          scale_f = item_ptr->f32_4;
          if ((s32) gt_fpu_bits(scale_f) < (s32) gt_fpu_bits(record_ptr->f32_4))
          {
            item_ptr = record_ptr;
            offset = delta;
            scale_f = record_ptr->f32_4;
          }
        }
      }
      else
      {
        item_ptr = record_ptr;
        offset = delta;
        scale_f = record_ptr->f32_4;
      }
      value_f = item_ptr->f32_0;
      delta = (offset * 2) + 2;
      item_ptr = (result * 8) + value;
      item_ptr->f32_4 = scale_f;
      item_ptr->f32_0 = value_f;
      result = offset;
    }
    while (delta < value3);
  }
  result = offset;
  if (value3 == delta)
  {
    result = delta + (-1);
    object_ptr = (result * 8) + value;
    word = object_ptr->u32_0;
    node_ptr = (offset * 8) + value;
    node_ptr->u32_4 = object_ptr->u32_4;
    node_ptr->u32_0 = word;
  }
  FUN_0038e790(value, result, value2, &frame.slot_20);
  return;
}
