/* GT PSP EBOOT 0x00403e24 - leaf helper */
#include "p2r9g_b16_00.h"
Arg0Object_7ffe04 *p2r9g_p2r9g_b16_00_00403e24(Arg0Object_7ffe04 *object, Arg1Object_f56df3 *object2)
{
  Frame_00403e24 frame;
  u32 *aux_ptr;
  u32 offset;
  LocalView_p2r9g_b16_00_00403e24_ptr2 *object_ptr;
  s32 delta;
  s32 distance;
  u32 stride;
  u32 state;
  u32 *temp_ptr;
  s32 amount;
  if (((void *) object2) != object)
  {
    amount = object2->s32_4;
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    state = (amount - ((s32) ((__INTPTR_TYPE__) temp_ptr))) >> 3;
    if (((u32) ((object->s32_8 - ((s32) ((__INTPTR_TYPE__) object_ptr))) >> 3)) < state)
    {
      delta = state * 8;
      distance = fn_str_pdi_ablock_2dd3_00331840(0x10, delta);
      FUN_004026f4(temp_ptr, amount, distance, &frame.slot_30);
      FUN_003ecbf0(object->s32_0, object->s32_4, frame.slot_2d);
      if (object->s32_0 != 0)
      {
        FUN_00331254(object->s32_0);
      }
      object->s32_8 = distance + delta;
      object->s32_0 = distance;
    }
    else
    {
      distance = object->s32_4;
      offset = (distance - ((s32) ((__INTPTR_TYPE__) object_ptr))) >> 3;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          stride = 0;
          do
          {
            stride = stride + 1;
            object_ptr->u32_0 = *temp_ptr;
            aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
            temp_ptr = (u32 *) (((u8 *) temp_ptr) + 8);
            object_ptr->u32_4 = *aux_ptr;
            object_ptr = ((void *) object_ptr) + 8;
          }
          while (stride != offset);
          temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
          amount = object2->s32_4;
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          distance = object->s32_4;
        }
        FUN_c944_004026f4(gt_ptr_from_u32(gt_u32_from_ptr((u8 *) temp_ptr) + ((distance - ((s32) ((__INTPTR_TYPE__) object_ptr))) & 0xfffffff8U)), amount, distance, &frame.slot_2f);
        delta = state << 3;
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            offset = offset + 1;
            object_ptr->u32_0 = *temp_ptr;
            aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
            temp_ptr = (u32 *) (((u8 *) temp_ptr) + 8);
            object_ptr->u32_4 = *aux_ptr;
            object_ptr = ((void *) object_ptr) + 8;
          }
          while (state != offset);
          distance = object->s32_4;
        }
        FUN_003ed070(object_ptr, distance, &frame.slot_2e);
        delta = state << 3;
      }
    }
    object->s32_4 = object->s32_0 + delta;
  }
  return object;
}
