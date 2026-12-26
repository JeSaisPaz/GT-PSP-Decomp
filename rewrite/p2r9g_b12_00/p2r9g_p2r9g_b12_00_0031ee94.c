/* GT PSP EBOOT 0x0031ee94 - leaf helper */
#include "p2r9g_b12_00.h"
#include "../include/gt_div.h"
void *p2r9g_p2r9g_b12_00_0031ee94(void *value, Arg1Object_2808e5 *value2, Arg2Object_c86d6a *object3)
{
  Frame_0031ee94 frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 offset;
  u16 result;
  s16 state;
  s32 status;
  s32 word;
  LocalView_p2r9g_b12_00_0031ee94_ptr *object_ptr;
  void *aux_ptr;
  u8 delta;
  u32 distance;
  LocalView_p2r9g_b12_00_0031ee94_ptr2 *item_ptr;
  u32 stride;
  u32 amount;
  LocalView_p2r9g_b12_00_0031ee94_ptr3 *node_ptr;
  u32 adjustment;
  s16 *temp_ptr;
  u32 increment;
  u32 shift;
  u32 size;
  u32 index;
  s16 byte_offset;
  LocalView_p2r9g_b12_00_0031ee94_ptr5 *record_ptr;
  u8 *call_ptr;
  void *cursor;
  u8 *data_ptr;
  s32 element_count;
  s16 *buffer;
  u8 *const bits = (u8 *) &frame + 5; /* sp+5: the 27 bytes of slot_dd..slot_c0 */
  call_ptr = ((void *) value2) + 4;
  /* the halfword table at sp+0x28 lies inside the 0x82-byte block memset at sp+0x24 */
  buffer = (s16 *) (void *) ((u8 *) &frame + 0x28);
  status = FUN_00415bec(gen_arru8_00564c74);
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031ee94_ptr5, object3->ptr_0);
  data_ptr = call_ptr;
  if (record_ptr != 0)
  {
    data_ptr = (void *) frame.slot_bc;
    element_count = object3->u32_8;
    cursor = (void *) GT_LOAD_P(void, object3->voidptr_c);
    FUN_00332018(data_ptr, 0, 0x82);
    distance = record_ptr->u32_0;
    size = distance & 0xf;
    if (size != 0)
    {
      do
      {
        index = (distance & 0xfffff) >> 0xc;
        stride = (distance & 0xfff) >> 4;
        item_ptr = (LocalView_p2r9g_b12_00_0031ee94_ptr2 *) ((__INTPTR_TYPE__) (element_count + (((distance & 0xfffffff) >> 0x14) * 4)));
        if (size == 4)
        {
          distance = (u32) buffer[index];
        }
        else
        {
          distance = 0;
          if (stride < value2->u16_6)
          {
            distance = (u32) (*((s16 *) ((call_ptr + ((s32) (stride * 2))) + 4)));
          }
        }
        if (((u32) ((s32) item_ptr->s16_0)) < 0x10)
        {
          stride = 1 << (((s32) item_ptr->s16_0) & 0x1fU);
          if ((distance & stride) == 0)
          {
            word = (s32) item_ptr->s16_2;
          }
          else
          {
            distance = distance | (-stride);
            word = (s32) item_ptr->s16_2;
          }
        }
        else
        {
          word = (s32) item_ptr->s16_2;
        }
        item_ptr = cursor + (word * 8);
        amount = (u32) item_ptr->s16_0;
        shift = (u32) item_ptr->s16_2;
        increment = (u32) item_ptr->s16_4;
        adjustment = (u32) item_ptr->s16_6;
        stride = 0;
        byte_offset = 0;
        if ((item_ptr->s16_6 != 0) || ((item_ptr->s16_4 != 0) || ((item_ptr->s16_2 != 0) || (item_ptr->s16_0 != 0))))
        {
          do
          {
            temp_ptr = ((void *) item_ptr) + 8;
            if (((s32) distance) < ((s32) amount))
            {
              amount = (u32) (*temp_ptr);
            }
            else
              if (((s32) shift) < ((s32) distance))
            {
              amount = (u32) (*temp_ptr);
            }
            else
            {
              if (((amount != increment) || ((stride = distance, shift != adjustment))) && ((stride = adjustment, increment != adjustment)))
              {
                stride = increment + (u32) gt_sdiv((s32) ((u32) (((s32) (shift - amount)) >> 1) + ((u32) (s32) (adjustment - increment)) * ((u32) (s32) (distance - amount))), (s32) (shift - amount));
              }
              amount = (u32) (*temp_ptr);
            }
            byte_offset = (s16) stride;
            shift = (u32) item_ptr->s16_a;
            increment = (u32) item_ptr->s16_c;
            adjustment = (u32) item_ptr->s16_e;
            item_ptr = (void *) temp_ptr;
          }
          while (((increment != 0) || ((amount != 0) || (shift != 0))) || (adjustment != 0));
        }
        if (size == 2)
        {
          buffer[index] = byte_offset + buffer[index];
        }
        else
          if (size < 3)
        {
          if (size == 1)
          {
            label_1:
            buffer[index] = byte_offset;

          }
        }
        else
          if (size == 3)
        {
          buffer[index] = buffer[index] - byte_offset;
        }
        else
          if (size == 4)
          goto label_1;
        if (index < frame.slot_ba)
        {
          distance = record_ptr->u32_4;
        }
        else
        {
          frame.slot_ba = ((s16) index) + 1;
          distance = record_ptr->u32_4;
        }
        record_ptr = (void *) (&record_ptr->u32_4);
        size = distance & 0xf;
      }
      while (size != 0);
    }
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031ee94_ptr5, object3->ptr_4);
  object_ptr = (void *) FUN_91c7_0031d894(value2);
  cursor = (void *) GT_LOAD_P(void, object3->voidptr_10);
  if (record_ptr != 0)
  {
    frame.slot_dc = 0;
    frame.slot_dd[0] = 0;
    frame.slot_dd[1] = 0;
    frame.slot_dd[2] = 0;
    frame.slot_d8 = 0;
    frame.slot_d4 = 0;
    frame.slot_d0 = 0;
    frame.slot_cc = 0;
    frame.slot_c8 = 0;
    frame.slot_c4 = 0;
    frame.slot_c0 = 0;
    frame.slot_e0 = ((u32) object_ptr->u16_2) << 0x10;
    distance = record_ptr->u32_0;
    while (size = distance & 0x1f, size != 0)
    {
      index = (distance & 0xffffff) >> 0x10;
      amount = distance >> 0x18;
      stride = (distance >> 8) & 0xff;
      if (size == 3)
      {
        offset = object_ptr->u8_4;
        if (amount == 0)
          goto label_2;
        size = 0;
        distance = index;
        do
        {
          adjustment = distance + 1;
          distance = adjustment & 0xff;
          increment = index + size;
          delta = 0;
          if (((s32) stride) < ((s32) ((u32) offset)))
          {
            delta = (u8) (((((s32) ((u32) (*((((u8 *) object_ptr) + (((s32) stride) >> 3)) + 5)))) >> (stride & 7)) & 1U) << (increment & 7));
          }
          bits[(((s32) increment) >> 3)] = ((~((u8) (1 << (increment & 7)))) & bits[(((s32) increment) >> 3)]) | delta;
          if (((s32) frame.slot_dc) <= ((s32) increment))
          {
            frame.slot_dc = adjustment & 0xff;
          }
          size = size + 1;
          stride = stride + 1;
        }
        while (amount != size);
        distance = record_ptr->u32_4;
      }
      else
      {
        if (index == 0xfe)
        {
          if (status == 0)
            goto label_3;
          label_4:
          index = 6;

          element_count = 0;
          adjustment = 6;
        }
        else
        {
          element_count = ((s32) index) >> 3;
          adjustment = index & 7;
          if (index == 0xff)
          {
            if (status == 0)
              goto label_4;
            label_3:
            index = 5;

            element_count = 0;
            adjustment = 5;
          }
        }
        if (size == 1)
        {
          size = 4;
          distance = 0;
        }
        else
          if (size == 2)
        {
          size = 5;
          distance = 1;
        }
        else
          if (size < 0x10)
        {
          node_ptr = (LocalView_p2r9g_b12_00_0031ee94_ptr3 *) (((u8 *) object_ptr) + 5);
          amount = (u32) object_ptr->u8_4;
          if (9 < size)
          {
            size = size - 6;
            node_ptr = (LocalView_p2r9g_b12_00_0031ee94_ptr3 *) (((u8 *) (&frame.slot_dc)) + 1);
            amount = frame.slot_dc;
          }
          if (stride < amount)
          {
            distance = ((s32) ((u32) ((u8 *) node_ptr)[((s32) stride) >> 3])) >> ((distance >> 8) & 7);
          }
          else
          {
            distance = 0;
          }
        }
        else
        {
          if (size < 0x16)
          {
            size = size - 0xc;
            node_ptr = (void *) call_ptr;
          }
          else
          {
            size = size - 0x12;
            node_ptr = (void *) frame.slot_bc;
          }
          if (stride < node_ptr->u16_2)
          {
            byte_offset = 0xff;
            state = 0x80;
            if (cursor != 0)
            {
              item_ptr = cursor + (amount * 4);
              byte_offset = item_ptr->s16_2;
              state = item_ptr->s16_0;
            }
            if (state <= (*((s16 *) (((u8 *) (((void *) node_ptr) + ((s32) (stride * 2)))) + 4))))
            {
              if (byte_offset < (*((s16 *) (((u8 *) (((void *) node_ptr) + ((s32) (stride * 2)))) + 4))))
              {
                distance = 0;
              }
              else
              {
                distance = 1;
              }
              goto label_5;
            }
          }
          distance = 0;
        }
        label_5:
        stride = ((s32) ((u32) ((u8) bits[element_count]))) >> adjustment;

        switch (size)
        {
          case 4:
            stride = stride & distance;
            break;

          case 5:
            stride = stride | distance;
            break;

          case 6:
            stride = stride ^ distance;
            break;

          case 7:
            stride = stride & (~distance);
            break;

          case 8:
            stride = stride | (~distance);
            break;

          case 9:
            stride = stride ^ (~distance);

        }

        offset = (u8) (1 << adjustment);
        delta = bits[element_count] | offset;
        if ((stride & 1) == 0)
        {
          delta = delta - offset;
        }
        bits[element_count] = delta;
        if (frame.slot_dc <= index)
        {
          frame.slot_dc = (u32) ((u8) (((s8) index) + 1));
        }
        label_2:
        distance = record_ptr->u32_4;

      }
      record_ptr = (void *) (&record_ptr->u32_4);
    }

    object_ptr = (void *) (&frame.slot_e0);
  }
  result = value2->u16_2;
  aux_ptr = (void *) FUN_0031d8a4(value2);
  FUN_0031d5b8(value, result, data_ptr, object_ptr, aux_ptr);
  return value;
}
/* gt-local-literal: compiler-generated switch jump table */
