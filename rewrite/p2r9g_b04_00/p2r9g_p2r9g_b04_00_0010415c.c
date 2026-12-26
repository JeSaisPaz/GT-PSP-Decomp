/* GT PSP EBOOT 0x0010415c - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_0010415c(Arg0Object_3623f0 *object)
{
  LocalView_p2r9g_b04_00_0010415c_tmp *object_ptr;
  u32 state;
  s32 offset;
  s32 delta;
  u32 distance;
  if (object->s32_0 == 0x34504552)
  {
    delta = ((s32) ((__INTPTR_TYPE__) object)) - object->s32_4;
    object_ptr = (LocalView_p2r9g_b04_00_0010415c_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010415c_tmp, object->ptr_24)) + delta);
    GT_STORE_P(object->ptr_4 , (void *) ((void *) object));
    distance = 0;
    offset = 0;
    GT_STORE_P(object->ptr_24 , (void *) object_ptr);
    state = 0;
    if (object->s32_20 != 0)
    {
      while (1)
      {
        FUN_00104098(object_ptr, delta);
        state = object->s32_20;
        distance = distance + 1;
        offset = offset + 0x7c;
        if (state <= distance)
          break;
        object_ptr = (LocalView_p2r9g_b04_00_0010415c_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010415c_tmp, object->ptr_24)) + offset);
      }

    }
    object->s32_30 = delta + object->s32_30;
    object->s32_38 = delta + object->s32_38;
    object->s32_40 = delta + object->s32_40;
    object->f32_18 = GenBitsF32((u32) 0);
    if (state != 0)
    {
      distance = 0;
      offset = 0;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010415c_tmp, object->ptr_24);
      do
      {
        distance = distance + 1;
        offset = offset + 0x7c;
        if (((float) object->f32_18) < object_ptr->f32_8)
        {
          object->f32_18 = object_ptr->f32_8;
        }
        object_ptr = (LocalView_p2r9g_b04_00_0010415c_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010415c_tmp, object->ptr_24)) + offset);
      }
      while (distance < state);
    }
  }
  return;
}
