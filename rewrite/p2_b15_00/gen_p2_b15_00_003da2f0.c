/* GT PSP EBOOT 0x003da2f0 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003da2f0(Arg0Object_c71c30 *object, s32 value2, Arg2Object_250125 *object3)
{
  Frame_003da2f0 frame;
  s32 offset;
  s32 delta;
  void *cursor;
  void *aux_ptr;
  u32 result;
  s32 distance;
  s32 stride;
  s32 amount;
  if (value2 != 0)
  {
    amount = 0;
    frame.slot_40 = value2;
    do
    {
      amount = amount + 1;
      if (object != 0)
      {
        cursor = 0;
        distance = 0;
        object->u32_0 = object3->u32_0;
        stride = 0;
        delta = object3->u32_8;
        offset = object3->u32_4;
        object->u32_8 = 0;
        offset = (delta - offset) >> 1;
        object->u32_4 = 0;
        object->u32_c = 0;
        if (offset != 0)
        {
          distance = offset << 1;
          cursor = FUN_7699_00331da0(distance);
        }
        GT_STORE_P(object->ptr_8 , cursor);
        GT_STORE_P(object->ptr_4 , cursor);
        aux_ptr = GT_LOAD_P(void, object3->voidptr_4);
        result = object3->u32_8;
        GT_STORE_P(object->ptr_c , cursor + distance);
        aux_ptr = FUN_ea6b_003d98d8(aux_ptr, result, cursor, frame.slot_4f);
        GT_STORE_P(object->ptr_8 , aux_ptr);
        cursor = 0;
        offset = object3->u32_14;
        delta = object3->u32_10;
        object->u32_14 = 0;
        offset = (offset - delta) >> 1;
        object->u32_10 = 0;
        object->u32_18 = 0;
        if (offset != 0)
        {
          stride = offset << 1;
          cursor = FUN_7699_00331da0(stride);
        }
        GT_STORE_P(object->ptr_14 , cursor);
        GT_STORE_P(object->ptr_10 , cursor);
        aux_ptr = GT_LOAD_P(void, object3->voidptr_10);
        result = object3->u32_14;
        GT_STORE_P(object->ptr_18 , cursor + stride);
        aux_ptr = FUN_003d9910(aux_ptr, result, cursor, &frame.slot_50);
        GT_STORE_P(object->ptr_14 , aux_ptr);
      }
      object = ((void *) object) + 0x1c;
    }
    while (frame.slot_40 != amount);
  }
  return;
}
