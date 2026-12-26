/* GT PSP EBOOT 0x001fd014 - leaf helper */
#include "b07_proj_04.h"
s32 gen_b07_proj_04_001fd014(Arg0Object_fcf779 *value, float *object2, float *object3)
{
  Frame_001fd014 frame;
  LocalView_b07_proj_04_001fd014_tmp *object_ptr;
  s32 offset;
  float value_f;
  offset = 0;
  for (object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fd014_tmp, value->ptr_f4); object_ptr != 0; object_ptr = FUN_00164a38(object_ptr))
  {
    if ((object_ptr->u32_e0 & 0x1000) == 0)
    {
      offset = offset + 1;
      FUN_b940_0016635c(object_ptr, 0, 0, &frame.slot_30, frame.slot_2c);
      value_f = *object2;
      if (value_f < frame.slot_30)
      {
        value_f = frame.slot_30;
      }
      *object2 = value_f;
      value_f = *object3;
      if ((*object3) < frame.slot_2c[0])
      {
        value_f = frame.slot_2c[0];
      }
      *object3 = value_f;
    }
  }

  return offset;
}
