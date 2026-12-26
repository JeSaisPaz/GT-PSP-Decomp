/* GT PSP EBOOT 0x0034e40c - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0034e40c(Arg0Object_55552b *object, u32 value2, u32 value3)
{
  u16 *aux_ptr;
  u8 *temp_ptr;
  s32 result;
  u32 offset;
  s32 delta;
  s32 distance;
  s32 state;
  u32 word;
  LocalView_p2_b13_00_0034e40c_ptr3 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b13_00_0034e40c_ptr3, object->ptr_0);
  if (object_ptr != 0)
  {
    object->u32_44 = value3;
    if (value3 != 0)
    {
      object_ptr->u32_0 = (object_ptr->u32_0 & 0xff000000) | (value3 & 0xffffff);
      object_ptr->u32_4 = (object_ptr->u32_4 & 0xff000000) | ((value3 & 0xff000000) >> 8);
      object_ptr = ((void *) object_ptr) + 8;
    }
    word = object->u32_24;
    result = FUN_0034e320(word & 0xf);
    offset = object->u16_22 & 7;
    state = 4;
    if (2 < ((word & 0xf) - 8))
    {
      state = 1;
    }
    if (offset != 0xffffffff)
    {
      object = ((void *) object) + 0x40;
      distance = 0;
      do
      {
        object->u32_8 = value2;
        object_ptr->u32_0 = (object_ptr->u32_0 & 0xff000000) | (value2 & 0xffffff);
        distance = distance + 1;
        object_ptr->u32_4 = (object_ptr->u32_4 & 0xff00ffff) | ((value2 & 0xff000000) >> 8);
        object_ptr = ((void *) object_ptr) + 0xc;
        aux_ptr = ((void *) object) + 0xc;
        temp_ptr = ((u8 *) object) + 0xf;
        object = (void *) (&object->u32_8);
        delta = 1 << ((*temp_ptr) & 0x1f);
        if (state < delta)
        {
        }
        else
        {
          delta = state;
        }
        delta = (result * ((u32) (*aux_ptr))) * delta;
        if (delta < 0)
        {
          delta = delta + 7;
        }
        value2 = value2 + (delta >> 3);
      }
      while ((offset + 1) != distance);
    }
  }
  return;
}
