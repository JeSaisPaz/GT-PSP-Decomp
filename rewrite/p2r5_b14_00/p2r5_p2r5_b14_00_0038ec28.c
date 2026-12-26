/* GT PSP EBOOT 0x0038ec28 - leaf helper */
#include "p2r5_b14_00.h"
void p2r5_p2r5_b14_00_0038ec28(Arg0Object_c76783 *object, float *object2)
{
  Frame_0038ec28 frame;
  float value_f;
  float *cursor;
  float *scan_ptr;
  s32 offset;
  LocalView_p2r5_b14_00_0038ec28_fval4 *object_ptr;
  s32 delta;
  if (((void *) object) != object2)
  {
    object_ptr = (void *) (&object->f32_8);
    delta = ((u8 *) object_ptr) - ((u8 *) object);
    if (((void *) object_ptr) != object2)
    {
      do
      {
        frame.slot_30 = object_ptr->f32_0;
        frame.slot_2c = object_ptr->f32_4;
        if ((frame.slot_30 < object->f32_0) || ((frame.slot_30 <= object->f32_0) && ((s32) gt_fpu_bits(frame.slot_2c) < (s32) gt_fpu_bits(object->f32_4))))
        {
          if (0 < (delta >> 3))
          {
            offset = 0;
            cursor = (void *) object_ptr;
            scan_ptr = ((void *) object_ptr) + 8;
            do
            {
              value_f = cursor[-1];
              offset = offset + 1;
              scan_ptr[-2] = cursor[-2];
              scan_ptr[-1] = value_f;
              cursor = (float *) (((u8 *) cursor) + (-8));
              scan_ptr = (float *) (((u8 *) scan_ptr) + (-8));
            }
            while ((delta >> 3) != offset);
          }
          object->f32_4 = frame.slot_2c;
          object->f32_0 = frame.slot_30;
        }
        else
        {
          FUN_0038ea3c(object_ptr, &frame.slot_30);
        }
        object_ptr = ((void *) object_ptr) + 8;
        delta = delta + 8;
      }
      while (((void *) object2) != object_ptr);
    }
  }
  return;
}
