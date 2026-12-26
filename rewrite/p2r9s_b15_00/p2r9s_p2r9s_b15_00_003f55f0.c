/* GT PSP EBOOT 0x003f55f0 - leaf helper */
#include "p2r9s_b15_00.h"
#include "../include/gt_div.h"
Arg0Object_31e67e *p2r9s_p2r9s_b15_00_003f55f0(Arg0Object_31e67e *object, s32 *object2, s32 *object3)
{
  s32 *aux_ptr = 0; /* original returns unwritten v0 when object2==object skips the body; 0 matches the allowed deterministic choice. */
  Arg0Object_31e67e *object_ptr;
  s32 word;
  LocalView_p2r9s_b15_00_003f55f0_ptr3 *item_ptr;
  LocalView_p2r9s_b15_00_003f55f0_ptr4 *node_ptr;
  s32 offset;
  Arg0Object_31e67e *record_ptr;
  s32 delta;
  s32 state;
  s32 *temp_ptr;
  s32 *call_ptr;
  s32 value;
  s32 distance;
  s32 status;
  u8 *object3_bytes = (u8 *) object3;
  if (((void *) object2) != object)
  {
    if (object2 != object3)
    {
      offset = (object3_bytes - ((u8 *) object)) >> 3;
      distance = (((u8 *) object2) - ((u8 *) object)) >> 3;
      status = offset - distance;
      object_ptr = (void *) object2;
      if (distance == status)
      {
        return (Arg0Object_31e67e *) FUN_003f55b0(object, object2, object2, object);
      }
      object_ptr = (void *) FUN_003f4bd4(offset, distance);
      aux_ptr = (void *) object_ptr;
      if (0 < ((s32) ((__INTPTR_TYPE__) object_ptr)))
      {
        temp_ptr = ((void *) object) + ((status * 2) * 4);
        call_ptr = 0;
        do
        {
          value = object->s32_4;
          offset = object->s32_0;
          item_ptr = (void *) object;
          if (distance < status)
          {
            delta = 0;
            if (0 < gt_sdiv(status, (s32) ((__INTPTR_TYPE__) object_ptr)))
            {
              do
              {
                record_ptr = ((void *) item_ptr) + ((status * (-2)) * 4);
                delta = delta + 1;
                node_ptr = (void *) item_ptr;
                if (((void *) temp_ptr) < ((void *) item_ptr))
                {
                  state = record_ptr->s32_4;
                  item_ptr->s32_0 = record_ptr->s32_0;
                  item_ptr->s32_4 = state;
                  node_ptr = (void *) record_ptr;
                }
                item_ptr = ((void *) node_ptr) + ((distance * 2) * 4);
                aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
                state = item_ptr->s32_4;
                GT_STORE_P(node_ptr->ptr_0 , (void *) aux_ptr);
                node_ptr->s32_4 = state;
              }
              while (delta != gt_sdiv(status, (s32) ((__INTPTR_TYPE__) object_ptr)));
            }
          }
          else
          {
            aux_ptr = (s32 *) ((__INTPTR_TYPE__) (gt_sdiv(distance, (s32) ((__INTPTR_TYPE__) object_ptr))));
            state = ((s32) ((__INTPTR_TYPE__) aux_ptr)) + (-1);
            delta = 0;
            if (0 < state)
            {
              do
              {
                record_ptr = ((void *) item_ptr) + ((distance * 2) * 4);
                delta = delta + 1;
                node_ptr = (void *) item_ptr;
                if (((void *) item_ptr) < ((void *) (object3_bytes + ((distance * (-2)) * 4))))
                {
                  word = record_ptr->s32_4;
                  item_ptr->s32_0 = record_ptr->s32_0;
                  item_ptr->s32_4 = word;
                  node_ptr = (void *) record_ptr;
                }
                item_ptr = (LocalView_p2r9s_b15_00_003f55f0_ptr3 *) (((u8 *) node_ptr) + ((status * (-2)) * 4));
                aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
                word = item_ptr->s32_4;
                GT_STORE_P(node_ptr->ptr_0 , (void *) aux_ptr);
                node_ptr->s32_4 = word;
              }
              while (delta != state);
            }
          }
          call_ptr = (s32 *) (((u8 *) call_ptr) + 1);
          item_ptr->s32_0 = offset;
          object = (Arg0Object_31e67e *) (((u8 *) object) + 8);
          temp_ptr = (s32 *) (((u8 *) temp_ptr) + 8);
          item_ptr->s32_4 = value;
        }
        while (((void *) object_ptr) != call_ptr);
      }
    }
  }
  return (void *) aux_ptr;
}
