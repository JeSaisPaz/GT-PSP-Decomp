/* GT PSP EBOOT 0x0038ef48 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_0038ef48(Arg0Object_0e669a *object, void *value2, s32 value3)
{
  Frame_0038ef48 frame;
  void *aux_ptr;
  void *temp_ptr;
  Arg0Object_0e669a *object_ptr;
  Arg0Object_0e669a *item_ptr;
  float *call_ptr;
  s32 offset;
  s32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  void *data_ptr;
  u8 *object_bytes = (u8 *) object;
  data_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (((u8 *) value2) - object_bytes))))) >> 3));
  if (((s32) (((u32) ((__UINTPTR_TYPE__) data_ptr)))) < 0x11)
  {
    return;
  }
  delta = 0;
  offset = value3;
  if (value3 != 0)
  {
    do
    {
      item_ptr = ((void *) object) + (((((s32) ((__INTPTR_TYPE__) data_ptr)) / 2) * 2) * 4);
      ratio_f = object->f32_0;
      value_f = item_ptr->f32_0;
      call_ptr = (void *) (((u8 *) value2) + (-8));
      object_ptr = item_ptr;
      if (value_f <= ratio_f)
      {
        if (ratio_f <= value_f)
        {
          if ((s32) gt_fpu_bits(object->f32_4) < (s32) gt_fpu_bits(item_ptr->f32_4))
            goto label_1;
          scale_f = *call_ptr;
        }
        else
        {
          scale_f = *call_ptr;
        }
        if (scale_f <= ratio_f)
        {
          if ((scale_f < ratio_f) || ((*((s32 *) (((u8 *) value2) + (-4)))) <= (s32) gt_fpu_bits(object->f32_4)))
          {
            object_ptr = (void *) call_ptr;
            if ((scale_f <= value_f) && ((object_ptr = item_ptr, (value_f <= scale_f) && ((s32) gt_fpu_bits(item_ptr->f32_4) < (*((s32 *) (((u8 *) value2) + (-4))))))))
            {
              object_ptr = (void *) call_ptr;
            }
            goto label_2;
          }
          frame.slot_2c = object->f32_4;
          object_ptr = object;
        }
        else
        {
          frame.slot_2c = object->f32_4;
          object_ptr = object;
        }
        goto label_3;
      }
      label_1:
      scale_f = *((float *) (((u8 *) value2) + (-8)));

      if ((value_f < scale_f) || ((value_f <= scale_f) && ((s32) gt_fpu_bits(item_ptr->f32_4) < (*((s32 *) (((u8 *) value2) + (-4)))))))
      {
        label_2:
        frame.slot_2c = object_ptr->f32_4;

      }
      else
      {
        if (ratio_f < scale_f)
        {
          object_ptr = (void *) call_ptr;
          goto label_2;
        }
        if (ratio_f <= scale_f)
        {
          if ((s32) gt_fpu_bits(object->f32_4) < (*((s32 *) (((u8 *) value2) + (-4)))))
          {
            object_ptr = (void *) call_ptr;
            goto label_2;
          }
          frame.slot_2c = object->f32_4;
          object_ptr = object;
        }
        else
        {
          frame.slot_2c = object->f32_4;
          object_ptr = object;
        }
      }
      label_3:
      frame.slot_30 = object_ptr->f32_0;

      aux_ptr = (void *) FUN_0038eaa4(object, value2, &frame.slot_30);
      p2r9g_p2r9g_b14_00_0038ef48(aux_ptr, value2, offset + (-1));
      data_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (((u8 *) aux_ptr) - object_bytes))))) >> 3));
      if (((s32) (((u32) ((__UINTPTR_TYPE__) data_ptr)))) < 0x11)
      {
        return;
      }
      delta = delta + 1;
      value2 = aux_ptr;
      offset = offset + (-1);
    }
    while (value3 != delta);
  }
  FUN_0038ee58(object, value2, value2);
  return;
}
