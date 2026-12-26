/* GT PSP EBOOT 0x002c08d0 - leaf helper */
#include "p3_alclean_05.h"
s64 p3al_p3_alclean_05_002c08d0(Arg0Object_4a9929 *value, void *value2, s32 value3)
{
  Frame_002c08d0 frame;
  u32 offset;
  u32 delta;
  u32 *aux_ptr;
  u32 distance;
  s32 stride;
  u32 amount;
  s32 adjustment;
  u64 result;
  frame.slot_3c = 0;
  if (value3 != 0)
  {
    GT_STORE_P(frame.slot_38 , ((void *) value) + 0x134);
    distance = value->u32_120;
    stride = value->s32_124;
    frame.slot_3c = 0;
    do
    {
      frame.slot_40 = 0;
      while (1)
      {
        offset = value->u32_130;
        amount = value->u32_128;
        adjustment = value->s32_12c;
        frame.slot_50 = offset + amount;
        delta = distance + value3;
        frame.slot_4c = (((u32) (frame.slot_50 < offset)) + (((s32) offset) >> 0x1f)) + adjustment;
        frame.slot_54 = ((u32) (delta < distance)) + stride;
        frame.slot_58 = delta;
        if (((adjustment <= stride) && ((stride != adjustment) || (amount <= distance))) && ((stride < frame.slot_4c) || ((stride == frame.slot_4c) && (distance < frame.slot_50))))
          break;
        distance = distance & 0xffffffc0;
        result = FUN_003085c0(((void *) value) + 8, 0, distance, 0);
        if (((u32) result) != distance)
        {
          return -1;
        }
        if (((s32) (((u64) result) >> 0x20)) != 0)
        {
          return -1;
        }
        frame.slot_68 = (value3 + 0x3ffU) & 0xfffffc00;
        aux_ptr = &frame.slot_6c;
        if (frame.slot_68 < 0x2001)
        {
          aux_ptr = &frame.slot_68;
        }
        frame.slot_6c = 0x2000;
        offset = *aux_ptr;
        if (offset < 0x400)
        {
          offset = 0x400;
        }
        GT_STORE_P(frame.slot_64 , GT_LOAD_P(void, frame.slot_38));
        frame.slot_60 = offset;
        stride = FUN_00308650(((void *) value) + 8, &frame.slot_64);
        if (stride < 0)
        {
          return stride;
        }
        adjustment = ((u32) ((distance + stride) < distance)) + (stride >> 0x1f);
        if (stride < ((s32) offset))
        {
          frame.slot_40 = 1;
        }
        value->u32_128 = distance;
        value->u32_12c = 0;
        value->s32_130 = stride;
        if (value->s32_124 < adjustment)
        {
          distance = value->u32_120;
        }
        else
        {
          if (value->s32_124 != adjustment)
          {
            return frame.slot_3c;
          }
          if ((distance + stride) <= value->u32_120)
          {
            return frame.slot_3c;
          }
          distance = value->u32_120;
        }
        stride = value->s32_124;
      }

      if (frame.slot_4c < frame.slot_54)
      {
        aux_ptr = &frame.slot_50;
        label_1:
        delta = *aux_ptr;

      }
      else
      {
        aux_ptr = &frame.slot_58;
        if (frame.slot_4c != frame.slot_54)
          goto label_1;
        if (frame.slot_50 < delta)
        {
          aux_ptr = &frame.slot_50;
          goto label_1;
        }
      }
      adjustment = delta - distance;
      FUN_8369_00375a88(value2, ((u8 *) (((void *) value) + ((s32) (distance - amount)))) + 0x134, adjustment);
      distance = value->u32_120 + adjustment;
      stride = (((u32) (distance < value->u32_120)) + value->s32_124) + (adjustment >> 0x1f);
      frame.slot_3c = frame.slot_3c + adjustment;
      value2 = ((u8 *) value2) + adjustment;
      value->u32_120 = distance;
      value->s32_124 = stride;
      value3 = value3 - adjustment;
      if (frame.slot_40 != 0)
      {
        return frame.slot_3c;
      }
    }
    while (value3 != 0);
  }
  return frame.slot_3c;
}
