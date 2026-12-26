/* GT PSP EBOOT 0x0038ee58 - leaf helper */
#include "p2r5_b14_00.h"
void p2r5_p2r5_b14_00_0038ee58(Arg0Object_0e669a *object, float *object2, float *object3)
{
  Frame_0038ee58 frame;
  float value_f;
  Arg0Object_0e669a *object_ptr;
  float scale_f;
  FUN_0038e9a0(object, object2);
  if (object2 < object3)
  {
    object_ptr = (void *) object2;
    do
    {
      scale_f = object_ptr->f32_0;
      if (object->f32_0 <= scale_f)
      {
        if ((scale_f <= object->f32_0) && ((s32) gt_fpu_bits(object_ptr->f32_4) < (s32) gt_fpu_bits(object->f32_4)))
        {
          frame.slot_2c = object_ptr->f32_4;
          goto label_1;
        }
      }
      else
      {
        frame.slot_2c = object_ptr->f32_4;
        label_1:
        value_f = object->f32_4;

        object_ptr->f32_0 = object->f32_0;
        object_ptr->f32_4 = value_f;
        frame.slot_30 = scale_f;
        FUN_64ad_0038e850(object, 0, (((u8 *) object2) - ((u8 *) object)) >> 3, &frame.slot_30);
      }
      object_ptr = ((void *) object_ptr) + 8;
    }
    while (((void *) object_ptr) < ((void *) object3));
  }
  FUN_0038edb0(object, object2);
  return;
}
