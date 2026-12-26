/* GT PSP EBOOT 0x0033e204 - leaf helper */
#include "p2r4_b12_00.h"
s32 gen_p2r4_b12_00_0033e204(Arg0Object_6d1751 *object)
{
  s8 *aux_ptr;
  s16 state;
  s32 offset;
  s32 delta;
  s32 *temp_ptr;
  LocalView_p2r4_b12_00_0033e204_ptr3 *object_ptr;
  LocalView_p2r4_b12_00_0033e204_ptr4 *item_ptr;
  s32 distance;
  offset = GT_LOAD_FN(Vcall_0033e204_1, GT_LOAD_P(Vtable_0033e204_object, object->ptr_0)->ptr_90)(object);
  offset = offset * ((u32) object->u16_934);
  distance = offset + (-1);
  if (object->s32_8d4 == 0)
  {
    return offset;
  }
  delta = 0;
  temp_ptr = ((void *) object) + 0x454;
  if (((s8) object->s32_854) == '\0')
  {
    do
    {
      delta = delta + 1;
      if (object->s32_8d4 == delta)
      {
        return offset;
      }
      aux_ptr = (void *) (((u8 *) temp_ptr) + 0x401);
      temp_ptr = (s32 *) (((u8 *) temp_ptr) + 1);
    }
    while ((*aux_ptr) == '\0');
    if (delta < 0)
    {
      return offset;
    }
    delta = delta * 4;
  }
  else
  {
    delta = 0;
  }
  item_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) (((void *) object) + 0x454)) + delta))));
  if (item_ptr == 0)
  {
    return offset;
  }
  object_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033e204_ptr3, item_ptr->ptr_0);
  do
  {
    if (object_ptr == 0)
    {
      label_1:
      item_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033e204_ptr4, item_ptr->ptr_8);

    }
    else
    {
      state = object_ptr->s16_16;
      offset = GT_LOAD_FN(Vcall_0033e204_1, GT_LOAD_P(Vtable_0033e204_object, object->ptr_0)->ptr_90)(object);
      if (state == offset)
      {
        if (distance < object_ptr->s16_0)
        {
          distance = (s32) object_ptr->s16_0;
        }
        goto label_1;
      }
      item_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033e204_ptr4, item_ptr->ptr_8);
    }
    if (item_ptr == 0)
    {
      return distance + 1;
    }
    object_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033e204_ptr3, item_ptr->ptr_0);
  }
  while (1);
}
