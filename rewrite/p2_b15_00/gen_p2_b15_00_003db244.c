/* GT PSP EBOOT 0x003db244 - leaf helper */
#include "p2_b15_00.h"
Arg2Object_66766e *gen_p2_b15_00_003db244(Arg0Object_b51126 *object, u16 *object2, Arg2Object_66766e *object3)
{
  Frame_003db244 frame;
  s32 offset;
  s32 delta;
  void *cursor;
  void *aux_ptr;
  u32 result;
  s32 distance;
  while (((void *) object2) != object)
  {
    if (object3 != 0)
    {
      cursor = 0;
      distance = 0;
      object3->u16_0 = object->u16_0;
      delta = object->s32_4;
      offset = object->s32_8;
      object3->u32_4 = 0;
      offset = (offset - delta) >> 2;
      object3->u32_8 = 0;
      object3->u32_c = 0;
      if ((offset * (-0x49249249)) != 0)
      {
        distance = offset << 2;
        cursor = FUN_7699_00331da0(distance);
      }
      GT_STORE_P(object3->ptr_8 , cursor);
      GT_STORE_P(object3->ptr_4 , cursor);
      result = object->u32_8;
      aux_ptr = GT_LOAD_P(void, object->voidptr_4);
      GT_STORE_P(object3->ptr_c , cursor + distance);
      aux_ptr = FUN_003daad8(aux_ptr, result, cursor, frame.slot_30);
      GT_STORE_P(object3->ptr_8 , aux_ptr);
    }
    object3 = ((void *) object3) + 0x10;
    object = ((void *) object) + 0x10;
  }

  return object3;
}
