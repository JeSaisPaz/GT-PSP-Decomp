/* GT PSP EBOOT 0x00320df8 - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_00320df8(Arg0Object_bba40c *object, u32 value2, void *value3, s32 value4, u32 value5, s32 value6, s32 value7)
{
  Frame_00320df8 frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s16 offset;
  s16 delta;
  u8 word;
  u8 *aux_ptr;
  u16 value;
  LocalView_p2r9g_b12_00_00320df8_ptr2 *object_ptr;
  u32 distance;
  s32 stride;
  s16 *cursor;
  u32 data_word;
  u8 field_value;
  u16 raw_word;
  u32 bits;
  u32 code_word;
  u32 amount;
  s16 adjustment;
  s32 increment;
  u32 shift;
  LocalView_p2r9g_b12_00_00320df8_ptr4 *item_ptr;
  s32 size;
  u32 token;
  u16 *scan_ptr;
  s32 byte_offset;
  u32 element_count;
  u32 error_margin;
  u32 base_offset;
  object_ptr = (void *) (&frame.slot_170);
  frame.slot_48 = value6;
  frame.slot_4c = value2;
  if (value6 == 0)
  {
    value7 = 0x7fffffff;
  }
  GenStoreLE(&frame.slot_170, 0, 2, (u64) 0xffff);
  while (1)
  {
    object_ptr->u16_2 = 0xffff;
    object_ptr->u16_4 = 0xffff;
    object_ptr->u16_6 = 0;
    object_ptr->u16_8 = 0;
    object_ptr->u16_a = 0;
    object_ptr->u16_c = 0;
    object_ptr->u16_e = 0;
    object_ptr = ((void *) object_ptr) + 0x10;
    if (((void *) object_ptr) == (&frame.slot_60))
      break;
    object_ptr->u16_0 = 0xffff;
  }

  increment = (s32) ((u8 *) __builtin_alloca(((value4 * 4) + 0x1eU) & 0xfffffff0) - (u8 *) &frame.slot_170);
  item_ptr = (LocalView_p2r9g_b12_00_00320df8_ptr4 *) (((u8 *) (&frame.slot_170)) + increment);
  GT_STORE_P(frame.slot_44 , (void *) (((u8 *) (&frame.slot_170)) + increment));
  if (0 < value4)
  {
    increment = 0;
    do
    {
      distance = (u32) (*((u8 *) (value3 + increment)));
      adjustment = (s16) increment;
      if (distance != 0)
      {
        offset = *((s16 *) (((u8 *) (&frame.slot_170)) + ((s32) (((distance * 8) + 1) * 2))));
        stride = (s32) offset;
        item_ptr->u16_0 = 0xffff;
        aux_ptr = (void *) GT_LOAD_P(u8, frame.slot_44);
        item_ptr->u16_2 = 0;
        *((s16 *) (((u8 *) (&frame.slot_170)) + ((s32) (((distance * 8) + 1) * 2)))) = adjustment;
        if (stride < 0)
        {
          frame.slot_16c[(s32) (distance * 8)] = adjustment;
          *((s16 *) (((u8 *) (&frame.slot_170)) + ((s32) (distance * 16)))) = adjustment;
        }
        else
        {
          *((s16 *) (aux_ptr + (stride * 4))) = adjustment;
          if (increment != (stride + 1))
          {
            delta = frame.slot_16c[(s32) (distance * 8)];
            frame.slot_16c[(s32) (distance * 8)] = adjustment;
            *((s16 *) ((GT_LOAD_P(u8, frame.slot_44) + (delta * 4)) + 2)) = (offset - delta) + 1;
          }
        }
      }
      increment = increment + 1;
      item_ptr = ((void *) item_ptr) + 4;
    }
    while (increment != value4);
  }
  frame.slot_50 = 0;
  while (1)
  {
    if ((-1) < frame.slot_16c[frame.slot_50 * 8])
    {
      break;
    }
    frame.slot_50 = frame.slot_50 + 1;
    if (frame.slot_50 == 0x11)
    {
      frame.slot_50 = 0x11;
      break;
    }
  }
  if (((s32) value5) <= ((s32) frame.slot_50))
      {
        value5 = frame.slot_50;
      }

      increment = 1 << (value5 & 0x1f);
      frame.slot_54 = increment + 1;
      word = frame.slot_54 <= frame.slot_4c;
      object->u16_0 = 1;
      frame.slot_16c[(value5 * 8) + 2] = (s16) (1 << ((value5 - 1) & 0x1f));
      frame.slot_16c[(value5 * 8) + 4] = (s16) increment;
      object->s8_2 = (s8) value5;
      object->u8_3 = 0;
      frame.slot_16c[(value5 * 8) + 1] = 1;
      frame.slot_16c[(value5 * 8) + 3] = 0;
      distance = 0xffffffff;
      if (word)
      {
        code_word = frame.slot_50;
        if (((s32) frame.slot_50) < 0x11)
        {
          frame.slot_60 = value5 - frame.slot_50;
          distance = value5;
          element_count = frame.slot_50;
          do
          {
            adjustment = frame.slot_16c[element_count * 8];
            if ((-1) < adjustment)
            {
              code_word = element_count;
              error_margin = 0;
              if (((s32) element_count) < ((s32) value5))
              {
                code_word = value5;
                error_margin = frame.slot_60;
              }
              GT_STORE_P(frame.slot_58 , (u32 *) (((u8 *) (&frame.slot_170)) + (code_word * 16)));
              offset = frame.slot_16c[(code_word * 8) + 5];
              frame.slot_5c = (s32) offset;
              shift = (u32) frame.slot_16c[(code_word * 8) + 1];
              token = (u32) frame.slot_16c[(code_word * 8) + 2];
              amount = (u32) frame.slot_16c[(code_word * 8) + 3];
              increment = (s32) frame.slot_16c[(code_word * 8) + 4];
              base_offset = (u32) (*((s16 *) (((u8 *) (&frame.slot_170)) + (element_count * 16))));
              *((s16 *) ((GT_LOAD_P(u8, frame.slot_44) + (adjustment * 4)) + 2)) = ((*((s16 *) (((u8 *) (&frame.slot_170)) + (((element_count * 8) + 1) * 2)))) - adjustment) + 1;
              stride = 1 << (error_margin & 0x1f);
              error_margin = element_count - ((s32) offset);
              do
              {
                adjustment = *((s16 *) (((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, frame.slot_44))) + (base_offset * 4)))) + 2));
                scan_ptr = (u16 *) ((__INTPTR_TYPE__) ((frame.slot_48 + ((base_offset - value7) * 4)) + 2));
                byte_offset = 0;
                do
                {
                  data_word = frame.slot_54;
                  if (increment == 0)
                  {
                    error_margin = element_count - distance;
                    item_ptr = ((void *) object) + (((((s32) frame.slot_16c[(s32) ((distance * 8) + 1)]) + ((s32) frame.slot_16c[(s32) ((distance * 8) + 3)])) * 2) * 2);
                    item_ptr->u16_0 = (s16) frame.slot_54;
                    increment = 1 << (error_margin & 0x1f);
                    frame.slot_54 = frame.slot_54 + increment;
                    token = 1 << ((error_margin - 1) & 0x1f);
                    item_ptr->u8_3 = 0;
                    item_ptr->s8_2 = (s8) error_margin;
                    if (frame.slot_4c < frame.slot_54)
                    {
                      return 0xffffffff;
                    }
                    frame.slot_5c = distance;
                    amount = 0;
                    shift = data_word;
                    distance = element_count;
                  }
                  field_value = 0;
                  data_word = base_offset;
                  if (value7 <= ((s32) base_offset))
                  {
                    data_word = (u32) (*scan_ptr);
                    field_value = ~((u8) scan_ptr[-1]);
                  }
                  if (0 < stride)
                  {
                    size = 0;
                    do
                    {
                      item_ptr = ((void *) object) + ((s32) (((shift + amount) * 2) * 2));
                      item_ptr->s8_3 = (s8) error_margin;
                      item_ptr->u16_0 = (s16) data_word;
                      item_ptr->u8_2 = field_value;
                      bits = token;
                      if ((token & amount) != 0)
                      {
                        for (amount = amount ^ token; bits = ((s32) bits) >> 1, (amount & bits) != 0; amount = amount ^ bits)
                        {
                        }

                      }
                      size = size + 1;
                      amount = amount ^ bits;
                    }
                    while (stride != size);
                  }
                  increment = increment - stride;
                  if (increment == 0)
                  {
                    cursor = ((s16 *) (((u8 *) (&frame.slot_170)) - 4)) + (element_count * 8);
                    distance = element_count;
                    while (distance = distance - 1, ((s32) value5) <= ((s32) distance))
                    {
                      size = (*cursor) + (-1);
                      if (size == (-1))
                      {
                        cursor = cursor + (-8);
                      }
                      else
                      {
                        value = cursor[-2];
                        raw_word = cursor[-1];
                        *cursor = (s16) size;
                        if ((raw_word & value) != 0)
                        {
                          for (raw_word = raw_word ^ value; value = ((s16) value) >> 1, (raw_word & value) != 0; raw_word = raw_word ^ value)
                          {
                          }

                        }
                        cursor[-1] = raw_word ^ value;
                        if (size != 0)
                          break;
                        cursor = cursor + (-8);
                      }
                    }

                  }
                  byte_offset = byte_offset + 1;
                  base_offset = base_offset + 1;
                  scan_ptr = scan_ptr + 2;
                }
                while (byte_offset != adjustment);
                base_offset = (u32) (*((s16 *) ((GT_LOAD_P(u8, frame.slot_44) + (base_offset * 4)) + (-4))));
              }
              while ((-1) < ((s32) base_offset));
              frame.slot_16c[(code_word * 8) + 5] = (s16) frame.slot_5c;
              frame.slot_16c[(code_word * 8) + 1] = (s16) shift;
              frame.slot_16c[(code_word * 8) + 2] = (s16) token;
              frame.slot_16c[(code_word * 8) + 3] = (s16) amount;
              frame.slot_16c[(code_word * 8) + 4] = (s16) increment;
              code_word = element_count;
            }
            element_count = element_count + 1;
            frame.slot_60 = frame.slot_60 - 1;
          }
          while (element_count != 0x11);
          if (((s32) code_word) < ((s32) frame.slot_50))
          {
            return frame.slot_54;
          }
        }
        do
        {
          adjustment = frame.slot_16c[(frame.slot_50 * 8) + 4];
          offset = frame.slot_16c[(frame.slot_50 * 8) + 1];
          element_count = (u32) frame.slot_16c[(frame.slot_50 * 8) + 2];
          distance = (u32) frame.slot_16c[(frame.slot_50 * 8) + 3];
          if (adjustment != 0)
          {
            increment = 0;
            do
            {
              item_ptr = ((void *) object) + ((s32) (((distance + ((s32) offset)) * 2) * 2));
              item_ptr->u8_3 = 0;
              item_ptr->u16_0 = 0xffff;
              item_ptr->u8_2 = 0;
              error_margin = element_count;
              if ((distance & element_count) != 0)
              {
                for (distance = distance ^ element_count; error_margin = ((s32) error_margin) >> 1, (distance & error_margin) != 0; distance = distance ^ error_margin)
                {
                }

              }
              increment = increment + 1;
              distance = distance ^ error_margin;
            }
            while (adjustment != increment);
          }
          frame.slot_50 = frame.slot_50 + 1;
          distance = frame.slot_54;
        }
        while (((s32) frame.slot_50) <= ((s32) code_word));
      }
  return distance;
}
