/* GT PSP EBOOT 0x000f7728 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f7728(float *object, void *value2, void *value3, float *object4, float *object5)
{
  float *aux_ptr;
  u32 result;
  float *temp_ptr;
  float *call_ptr;
  float *data_ptr;
  float *work_ptr;
  LocalView_p2_b03_00_000f7728_fval6 *object_ptr;
  s32 offset;
  float value_f;
  offset = 0;
  temp_ptr = object;
  call_ptr = object4;
  data_ptr = object5;
  work_ptr = object5;
  object_ptr = (void *) object;
  do
  {
    value_f = *call_ptr;
    call_ptr = (float *) (((u8 *) call_ptr) + 4);
    if (value_f < (*temp_ptr))
    {
      if ((*data_ptr) <= 0.0f)
      {
        return 0;
      }
      FUN_000f7274(object_ptr->f32_0, value2, object4, object5, offset);
      FUN_734f_000f7274(object_ptr->f32_c, value3, object4, object5, offset);
      label_1:
      result = FUN_000f73d8(object, value2, value3, offset + 1);

      return result;
    }
    aux_ptr = (float *) (((u8 *) temp_ptr) + 12);
    temp_ptr = (float *) (((u8 *) temp_ptr) + 4);
    if ((*aux_ptr) < value_f)
    {
      if (0.0f <= (*data_ptr))
      {
        return 0;
      }
      FUN_000f7274(object_ptr->f32_c, value2, object4, object5, offset);
      FUN_734f_000f7274(object_ptr->f32_0, value3, object4, object5, offset);
      goto label_1;
    }
    data_ptr = (float *) (((u8 *) data_ptr) + 4);
    if ((*work_ptr) != 0.0f)
    {
      FUN_00375bac(value2, object4, 0xc);
      if ((*work_ptr) < 0.0f)
      {
        value_f = object_ptr->f32_0;
      }
      else
      {
        value_f = object_ptr->f32_c;
      }
      FUN_734f_000f7274(value_f, value3, object4, object5, offset);
      goto label_1;
    }
    offset = offset + 1;
    object_ptr = ((void *) object_ptr) + 4;
    work_ptr = (float *) (((u8 *) work_ptr) + 4);
    if (offset == 3)
    {
      return 0;
    }
  }
  while (1);
}
