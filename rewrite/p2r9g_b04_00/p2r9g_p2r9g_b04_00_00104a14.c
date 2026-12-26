/* GT PSP EBOOT 0x00104a14 - leaf helper */
#include "p2r9g_b04_00.h"
#include "../include/gt_fpu.h"
u32 p2r9g_p2r9g_b04_00_00104a14(Arg0Object_3dea38 *value, Arg1Object_4eb2d2 *value2, Arg2Object_d0ad12 *object3)
{
  Frame_00104a14 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 offset;
  s32 delta;
  u32 index;
  u32 distance;
  u32 count;
  s32 position;
  s32 state;
  u32 *aux_ptr;
  LocalView_p2r9g_b04_00_00104a14_ptr2 *object_ptr;
  s32 stride;
  s32 amount;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  s32 buffer[2];
  u8 *buffer_bytes = (u8 *) buffer;
  delta = FUN_00104260(((void *) value2) + 0x20, object3, &frame.slot_4f0, &frame.slot_4ec);
  if (delta != 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00104a14_ptr2, value2->ptr_98);
    if (0.0f <= frame.slot_4f0)
    {
      delta_f = object3->f32_c;
      time_f = object3->f32_10;
      value_f = object3->f32_14;
      factor_f = object3->f32_0;
      weight_f = object3->f32_4;
      scale_f = object3->f32_8;
      frame.slot_4e0[0] = frame.slot_4f0;
      frame.slot_4e0[1] = GenAddF(factor_f, GenMulF(frame.slot_4f0, delta_f));
      frame.slot_4e0[2] = GenAddF(weight_f, GenMulF(frame.slot_4f0, time_f));
      frame.slot_4e0[3] = GenAddF(scale_f, GenMulF(frame.slot_4f0, value_f));
    }
    else
    {
      factor_f = object3->f32_0;
      weight_f = object3->f32_4;
      scale_f = object3->f32_8;
      delta_f = object3->f32_c;
      time_f = object3->f32_10;
      value_f = object3->f32_14;
      frame.slot_4e0[0] = 0.0f;
      frame.slot_4e0[1] = factor_f;
      frame.slot_4e0[2] = weight_f;
      frame.slot_4e0[3] = scale_f;
    }
    frame.slot_4d0 = 0;
    frame.slot_4c8 = frame.slot_4ec;
    frame.slot_4bc = GenAddF(scale_f, GenMulF(frame.slot_4ec, value_f));
    frame.slot_4c4 = GenAddF(factor_f, GenMulF(frame.slot_4ec, delta_f));
    frame.slot_4c0 = GenAddF(weight_f, GenMulF(frame.slot_4ec, time_f));
    if (object_ptr != 0)
    {
      delta = 1;
      state = 0;
      do
      {
        amount = delta << 3;
        count = object_ptr->u32_0;
        while (1)
        {
          distance = count & 3;
          position = distance - 1;
          if (distance == 0)
            break;
          value_f = (float) object_ptr->f32_4;
          if (0.0f <= GenSubF(value_f, frame.slot_4e0[((state * 6) + position) + 1]))
          {
            if (value_f < frame.slot_4e0[((amount + (delta * (-2))) + position) + 1])
            {
              if (GenSubF(value_f, frame.slot_4e0[((state * 6) + position) + 1]) == 0.0f)
                goto label_1;
              aux_ptr = 0;
              if ((count >> 3) != 0)
              {
                aux_ptr = (u32 *) (((u8 *) object_ptr) + (count >> 3));
              }
              object_ptr = ((void *) object_ptr) + 8;
              if ((count & 4) == 0)
              {
                object_ptr = 0;
              }
              goto label_2;
            }
            stride = delta << 5;
            if ((count & 4) != 0)
            {
              object_ptr = ((void *) object_ptr) + 8;
              goto label_3;
            }
            label_4:
            stride = stride - amount;

            state = delta;
            goto label_5;
          }
          if (value_f < frame.slot_4e0[((amount + (delta * (-2))) + position) + 1])
          {
            label_1:
            stride = delta << 5;

            if ((count >> 3) == 0)
              goto label_4;
            object_ptr = (LocalView_p2r9g_b04_00_00104a14_ptr2 *) (((u8 *) object_ptr) + (count >> 3));
          }
          else
          {
            aux_ptr = 0;
            if ((count & 4) != 0)
            {
              aux_ptr = ((void *) object_ptr) + 8;
            }
            object_ptr = (LocalView_p2r9g_b04_00_00104a14_ptr2 *) (((u8 *) object_ptr) + (count >> 3));
            if ((count >> 3) == 0)
            {
              object_ptr = 0;
            }
            label_2:
            scale_f = 1.0f / ((float *) (((void *) object3) + (position * 4)))[3];

            count = distance - 3;
            if (distance < 3)
            {
              count = distance;
            }
            index = distance + 1;
            if (2 < (distance + 1))
            {
              index = distance - 2;
            }
            delta_f = GenSubF(value_f, ((float *) object3)[position]);
            factor_f = GenBitsF32((u32) ((u32 *) (((void *) object3) + ((s32) (count * 4))))[3]);
            weight_f = GenBitsF32((u32) ((u32 *) (((u8 *) object3) + ((s32) (index * 4))))[3]);
            ratio_f = GenBitsF32((u32) ((u32 *) object3)[(s32) count]);
            time_f = GenBitsF32((u32) ((u32 *) object3)[(s32) index]);
            stride = delta + 1;
            if (state == (delta + 1))
            {
              stride = delta + 2;
            }
            amount = stride * 8;
            offset = stride * 6;
            frame.slot_4e0[(offset + position) + 1] = value_f;
            frame.slot_4e0[(s32) ((offset + count) + 1)] = GenAddF(ratio_f, GenMulF(scale_f, GenMulF(delta_f, factor_f)));
            buffer[(stride * 6) + 1] = delta;
            buffer[stride * 6] = (s32) ((__INTPTR_TYPE__) aux_ptr);
            frame.slot_4e0[(s32) ((offset + index) + 1)] = GenAddF(time_f, GenMulF(scale_f, GenMulF(delta_f, weight_f)));
            frame.slot_4e0[stride * 6] = GenMulF(scale_f, delta_f);
            delta = stride;
          }
          label_3:
          if (object_ptr == 0)
          {
            stride = delta << 5;
            goto label_4;
          }

          count = object_ptr->u32_0;
        }

        position = FUN_0010435c(frame.slot_4e0[state * 6], *((float *) (((u8 *) frame.slot_4e0) + ((delta * 0x20) - amount))), value, value2, object3, (LocalView_p2r9g_b04_00_00104a14_ptr2 *) (((u8 *) object_ptr) + 8), count >> 2);
        stride = (delta * 0x20) - amount;
        state = delta;
        if (position != 0)
        {
          GT_STORE_P(value->ptr_34 , (u8 *) ((__INTPTR_TYPE__) (((u8 *) object_ptr) - ((u8 *) value2))));
          return 1;
        }
        label_5:
        object_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (buffer_bytes + stride))));

        delta = *((s32 *) ((buffer_bytes + stride) + 4));
      }
      while (object_ptr != 0);
    }
  }
  return 0;
}
