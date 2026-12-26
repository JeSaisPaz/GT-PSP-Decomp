/* GT PSP EBOOT 0x003db14c - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003db14c(Arg0Object_66766e *object, s32 value2, Arg2Object_b51126 *object3)
{
  Frame_003db14c frame;
  s32 offset;
  s32 delta;
  void *cursor;
  void *aux_ptr;
  u32 result;
  s32 distance;
  s32 stride;
  if (value2 != 0)
  {
    stride = 0;
    do
    {
      stride = stride + 1;
      if (object != 0)
      {
        cursor = 0;
        distance = 0;
        object->u16_0 = object3->u16_0;
        delta = object3->s32_4;
        offset = object3->s32_8;
        object->u32_4 = 0;
        offset = (offset - delta) >> 2;
        object->u32_8 = 0;
        object->u32_c = 0;
        if ((offset * (-0x49249249)) != 0)
        {
          distance = offset << 2;
          cursor = FUN_7699_00331da0(distance);
        }
        GT_STORE_P(object->ptr_8 , cursor);
        GT_STORE_P(object->ptr_4 , cursor);
        aux_ptr = GT_LOAD_P(void, object3->voidptr_4);
        result = object3->u32_8;
        GT_STORE_P(object->ptr_c , cursor + distance);
        aux_ptr = FUN_003daad8(aux_ptr, result, cursor, frame.slot_40);
        GT_STORE_P(object->ptr_8 , aux_ptr);
      }
      object = ((void *) object) + 0x10;
    }
    while (stride != value2);
  }
  return;
}
