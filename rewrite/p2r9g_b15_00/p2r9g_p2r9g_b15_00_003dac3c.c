/* GT PSP EBOOT 0x003dac3c - leaf helper */
#include "p2r9g_b15_00.h"
Arg0Object_7ffe04 *p2r9g_p2r9g_b15_00_003dac3c(Arg0Object_7ffe04 *object, Arg1Object_f56df3 *object2)
{
  Frame_003dac3c frame;
  u8 *aux_ptr;
  u32 offset;
  s32 delta;
  LocalView_p2r9g_b15_00_003dac3c_ptr2 *object_ptr;
  u32 distance;
  s32 stride;
  u32 state;
  u8 *temp_ptr;
  s32 amount;
  if (((void *) object2) != object)
  {
    amount = object2->s32_4;
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    state = (amount - ((s32) ((__INTPTR_TYPE__) temp_ptr))) >> 1;
    if (((u32) ((object->s32_8 - ((s32) ((__INTPTR_TYPE__) object_ptr))) >> 1)) < state)
    {
      delta = 0;
      stride = 0;
      if (state != 0)
      {
        delta = state << 1;
        stride = FUN_e041_00331da0(delta);
      }
      FUN_003d9910(temp_ptr, amount, stride, &frame.slot_30);
      FUN_5f3d_003d97c8(object->s32_0, object->s32_4, frame.slot_2d);
      if (object->s32_0 != 0)
      {
        FUN_5ca4_00331254(object->s32_0);
      }
      object->s32_8 = stride + delta;
      object->s32_0 = stride;
    }
    else
    {
      stride = object->s32_4;
      offset = (stride - ((s32) ((__INTPTR_TYPE__) object_ptr))) >> 1;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          distance = 0;
          do
          {
            distance = distance + 1;
            object_ptr->u8_0 = *temp_ptr;
            aux_ptr = temp_ptr + 1;
            temp_ptr = temp_ptr + 2;
            object_ptr->u8_1 = *aux_ptr;
            object_ptr = ((void *) object_ptr) + 2;
          }
          while (offset != distance);
          temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
          amount = object2->s32_4;
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          stride = object->s32_4;
        }
        FUN_003d9910(gt_ptr_from_u32(gt_u32_from_ptr(temp_ptr) + (u32) ((stride - ((s32) ((__INTPTR_TYPE__) object_ptr))) & 0xfffffffe)), amount, stride, &frame.slot_2f);
        delta = state << 1;
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            offset = offset + 1;
            object_ptr->u8_0 = *temp_ptr;
            aux_ptr = temp_ptr + 1;
            temp_ptr = temp_ptr + 2;
            object_ptr->u8_1 = *aux_ptr;
            object_ptr = ((void *) object_ptr) + 2;
          }
          while (state != offset);
          stride = object->s32_4;
        }
        FUN_00388fe0(object_ptr, stride, &frame.slot_2e);
        delta = state << 1;
      }
    }
    object->s32_4 = object->s32_0 + delta;
  }
  return object;
}
