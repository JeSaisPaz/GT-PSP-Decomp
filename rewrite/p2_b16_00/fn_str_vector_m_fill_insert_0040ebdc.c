/* GT PSP EBOOT 0x0040ebdc - leaf helper */
#include "p2_b16_00.h"
void fn_str_vector_m_fill_insert_0040ebdc(Arg0Object_20387f *object, s32 value2, u32 value3, void *value4)
{
  Frame_0040ebdc frame;
  u32 *aux_ptr;
  s32 offset;
  s32 delta;
  u32 distance;
  s32 stride;
  s32 amount;
  frame.slot_30[0] = value3;
  if (value3 != 0)
  {
    if (((u32) ((object->s32_8 - object->s32_4) >> 4)) < value3)
    {
      distance = (object->s32_4 - object->s32_0) >> 4;
      frame.slot_48 = distance;
      if ((0xfffffff - distance) < value3)
      {
        FUN_1eba_00356ddc(gen_str_004a5108);
      }
      aux_ptr = frame.slot_30;
      if (value3 <= distance)
      {
        aux_ptr = &frame.slot_48;
      }
      stride = -0x10;
      if (distance <= (distance + (*aux_ptr)))
      {
        stride = (distance + (*aux_ptr)) * 0x10;
      }
      offset = fn_str_pdi_ablock_2dd3_00331840(0x10, stride);
      delta = FUN_0040e38c(object->s32_0, value2, offset, &frame.slot_4d);
      FUN_0040e3f0(delta, frame.slot_30[0], value4, &frame.slot_4e);
      delta = FUN_0040e38c(value2, object->s32_4, (frame.slot_30[0] * 0x10) + delta, &frame.slot_4f);
      FUN_0040e060(object->s32_0, object->s32_4, &frame.slot_50);
      if (object->s32_0 != 0)
      {
        FUN_00331254(object->s32_0);
      }
      object->s32_8 = offset + stride;
      object->s32_4 = delta;
      object->s32_0 = offset;
    }
    else
    {
      FUN_422e_001f6280(frame.slot_44, value4);
      stride = object->s32_4;
      distance = (stride - value2) >> 4;
      if (frame.slot_30[0] < distance)
      {
        FUN_0040e4bc(stride + (frame.slot_30[0] * (-0x10)), stride, stride, frame.slot_4a);
        offset = stride + (frame.slot_30[0] * (-0x10));
        delta = (offset - value2) >> 4;
        object->s32_4 = object->s32_4 + (frame.slot_30[0] * 0x10);
        if (0 < delta)
        {
          amount = 0;
          do
          {
            stride = stride + (-0x10);
            offset = offset + (-0x10);
            amount = amount + 1;
            FUN_fb5b_001f7570(stride, offset);
          }
          while (delta != amount);
        }
        FUN_0040e22c(value2, value2 + (frame.slot_30[0] * 0x10), frame.slot_44);
      }
      else
      {
        FUN_0040e51c(stride, frame.slot_30[0] - distance, frame.slot_44, &frame.slot_4b);
        offset = object->s32_4 + ((frame.slot_30[0] - distance) * 0x10);
        object->s32_4 = offset;
        FUN_0040e458(value2, stride, offset, &frame.slot_4c);
        object->s32_4 = object->s32_4 + (distance * 0x10);
        FUN_0040e22c(value2, stride, frame.slot_44);
      }
      FUN_001f5b74(frame.slot_44);
    }
  }
  return;
}
