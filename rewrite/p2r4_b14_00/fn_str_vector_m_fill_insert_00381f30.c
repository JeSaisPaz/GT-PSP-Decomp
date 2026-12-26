/* GT PSP EBOOT 0x00381f30 - leaf helper */
#include "p2r4_b14_00.h"
void fn_str_vector_m_fill_insert_00381f30(Arg0Object_b32b56 *object, void *value2, u32 value3, void *value4)
{
  u8 *value2_bytes = (u8 *) value2;
  Frame_00381f30 frame;
  u32 *aux_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  u32 stride;
  u32 *temp_ptr;
  u32 *call_ptr;
  s32 amount;
  frame.slot_30[0] = value3;
  if (value3 != 0)
  {
    if (((u32) ((object->s32_8 - object->s32_4) >> 2)) < value3)
    {
      stride = (object->s32_4 - object->s32_0) >> 2;
      frame.slot_34 = stride;
      if ((0x3fffffff - stride) < value3)
      {
        FUN_1eba_00356ddc(gen_str_00493bd8);
      }
      aux_ptr = frame.slot_30;
      if (value3 <= stride)
      {
        aux_ptr = &frame.slot_34;
      }
      amount = -4;
      if (stride <= (stride + (*aux_ptr)))
      {
        amount = (stride + (*aux_ptr)) * 4;
      }
      offset = FUN_2dd3_00257c20(amount, 4);
      delta = FUN_003819c4(object->s32_0, value2, offset, &frame.slot_3d);
      FUN_00381a28(delta, frame.slot_30[0], value4, &frame.slot_3e);
      delta = FUN_0301_003819c4(value2, object->s32_4, (frame.slot_30[0] * 4) + delta, &frame.slot_3f);
      FUN_003816b0(object->s32_0, object->s32_4, &frame.slot_40);
      distance = object->s32_0;
      if (distance != 0)
      {
        thunk_FUN_00331254(distance, ((object->s32_8 - distance) >> 2) << 2, 4);
      }
      object->s32_8 = offset + amount;
      object->s32_4 = delta;
      object->s32_0 = offset;
    }
    else
    {
      thunk_FUN_422e_00272abc(frame.slot_38, value4);
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
      stride = (((u8 *) temp_ptr) - value2_bytes) >> 2;
      if (frame.slot_30[0] < stride)
      {
        FUN_003816f4((u32 *) (((u8 *) temp_ptr) + ((s32) ((-frame.slot_30[0]) * 4))), temp_ptr, temp_ptr, frame.slot_3a);
        call_ptr = (u32 *) (((u8 *) temp_ptr) + ((s32) ((-frame.slot_30[0]) * 4)));
        amount = (((u8 *) call_ptr) - value2_bytes) >> 2;
        object->s32_4 = object->s32_4 + (frame.slot_30[0] * 4);
        if (0 < amount)
        {
          offset = 0;
          do
          {
            temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4));
            call_ptr = (u32 *) (((u8 *) call_ptr) + (-4));
            if (temp_ptr != call_ptr)
            {
              FUN_8cdc_00257ad8(temp_ptr, *call_ptr);
            }
            offset = offset + 1;
          }
          while (amount != offset);
        }
        FUN_00381b5c(value2, (void *) (value2_bytes + (frame.slot_30[0] * 4)), frame.slot_38);
      }
      else
      {
        FUN_994a_00381af4(temp_ptr, frame.slot_30[0] - stride, frame.slot_38, &frame.slot_3b);
        amount = object->s32_4 + ((frame.slot_30[0] - stride) * 4);
        object->s32_4 = amount;
        FUN_00381a90(value2, temp_ptr, amount, &frame.slot_3c);
        object->s32_4 = object->s32_4 + (stride * 4);
        FUN_00381b5c(value2, temp_ptr, frame.slot_38);
      }
      FUN_002579ec(frame.slot_38);
    }
  }
  return;
}
