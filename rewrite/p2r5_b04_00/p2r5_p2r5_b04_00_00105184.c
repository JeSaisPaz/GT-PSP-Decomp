/* GT PSP EBOOT 0x00105184 - leaf helper */
#include "p2r5_b04_00.h"
float p2r5_p2r5_b04_00_00105184(Arg0Object_2981da *object, Arg1Object_b7f455 *object2, void *value3)
{
  LocalView_p2r5_b04_00_00105184_fval *object_ptr;
  LocalView_p2r5_b04_00_00105184_ptr *item_ptr;
  u32 offset;
  float value_f;
  float scale_f;
  scale_f = 3.4028235e+38f;
  offset = 0;
  if (object->u16_2 == 0)
  {
    label_1:
    if (((s32) ((u32) object->u16_0)) <= ((s32) offset))
    {
      return scale_f;
    }

    object_ptr = value3 + (((u32) ((u32 *) object)[offset + 2]) * 0x10);
    value_f = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, object2->f32_0), GenMulF(object_ptr->f32_4, object2->f32_4)), GenMulF(object_ptr->f32_8, object2->f32_8)), object_ptr->f32_c);
    item_ptr = (LocalView_p2r5_b04_00_00105184_ptr *) (((u8 *) (((void *) object) + (offset * 2))) + 6);
    if (0.0f <= value_f)
    {
      do
      {
        offset = offset + 1;
        if (offset == object->u16_0)
        {
          return scale_f;
        }
        object_ptr = value3 + (((u32) item_ptr->u16_0) * 0x10);
        value_f = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, object2->f32_0), GenMulF(object_ptr->f32_4, object2->f32_4)), GenMulF(object_ptr->f32_8, object2->f32_8)), object_ptr->f32_c);
        item_ptr = ((void *) item_ptr) + 2;
      }
      while (0.0f <= value_f);
    }
  }
  else
  {
    object_ptr = value3 + (((u32) object->u16_4) * 0x10);
    value_f = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, object2->f32_0), GenMulF(object_ptr->f32_4, object2->f32_4)), GenMulF(object_ptr->f32_8, object2->f32_8)), object_ptr->f32_c);
    if (0.0f <= value_f)
    {
      scale_f = 3.4028235e+38f;
      offset = 0;
      item_ptr = (void *) object;
      do
      {
        offset = offset + 1;
        if (value_f < scale_f)
        {
          scale_f = value_f;
        }
        if (object->u16_2 == offset)
          goto label_1;
        object_ptr = value3 + (((u32) item_ptr->u16_6) * 0x10);
        value_f = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_4, object2->f32_4), GenMulF(object_ptr->f32_0, object2->f32_0)), GenMulF(object_ptr->f32_8, object2->f32_8)), object_ptr->f32_c);
        item_ptr = ((void *) item_ptr) + 2;
      }
      while (0.0f <= value_f);
    }
  }
  return value_f;
}
