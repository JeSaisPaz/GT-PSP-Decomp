/* GT PSP EBOOT 0x003da18c - leaf helper */
#include "p2_b15_00.h"
Arg2Object_c71c30 *gen_p2_b15_00_003da18c(Arg0Object_250125 *object, u32 *object2, Arg2Object_c71c30 *object3)
{
  Frame_003da18c frame;
  s32 offset;
  s32 delta;
  void *cursor;
  void *aux_ptr;
  u32 result;
  u32 *temp_ptr;
  s32 distance;
  s32 stride;
  GT_STORE_P(frame.slot_40 , object2);
  if (((void *) object2) != object)
  {
    do
    {
      temp_ptr = ((void *) object) + 0x1c;
      if (object3 != 0)
      {
        cursor = 0;
        distance = 0;
        object3->u32_0 = object->u32_0;
        stride = 0;
        delta = object->u32_4;
        offset = object->u32_8;
        object3->u32_4 = 0;
        offset = (offset - delta) >> 1;
        object3->u32_8 = 0;
        object3->u32_c = 0;
        if (offset != 0)
        {
          distance = offset << 1;
          cursor = FUN_7699_00331da0(distance);
        }
        GT_STORE_P(object3->ptr_8 , cursor);
        GT_STORE_P(object3->ptr_4 , cursor);
        aux_ptr = GT_LOAD_P(void, object->voidptr_4);
        result = object->u32_8;
        GT_STORE_P(object3->ptr_c , cursor + distance);
        aux_ptr = FUN_ea6b_003d98d8(aux_ptr, result, cursor, frame.slot_4f);
        GT_STORE_P(object3->ptr_8 , aux_ptr);
        cursor = 0;
        delta = object->u32_10;
        offset = object->u32_14;
        object3->u32_10 = 0;
        offset = (offset - delta) >> 1;
        object3->u32_14 = 0;
        object3->u32_18 = 0;
        if (offset != 0)
        {
          stride = offset << 1;
          cursor = FUN_7699_00331da0(stride);
        }
        GT_STORE_P(object3->ptr_14 , cursor);
        GT_STORE_P(object3->ptr_10 , cursor);
        result = object->u32_14;
        aux_ptr = GT_LOAD_P(void, object->voidptr_10);
        GT_STORE_P(object3->ptr_18 , cursor + stride);
        aux_ptr = FUN_003d9910(aux_ptr, result, cursor, &frame.slot_50);
        GT_STORE_P(object3->ptr_14 , aux_ptr);
      }
      object3 = ((void *) object3) + 0x1c;
      object = (void *) temp_ptr;
    }
    while (temp_ptr != GT_LOAD_P(u32, frame.slot_40));
  }
  return object3;
}
