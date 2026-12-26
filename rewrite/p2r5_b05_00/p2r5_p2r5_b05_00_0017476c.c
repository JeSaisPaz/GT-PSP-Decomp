/* GT PSP EBOOT 0x0017476c - leaf helper */
#include "p2r5_b05_00.h"
void p2r5_p2r5_b05_00_0017476c(Arg0Object_719e19 *value, u32 value2)
{
  Frame_0017476c frame;
  s32 state;
  u32 offset;
  s32 delta;
  u32 *aux_ptr;
  void *cursor;
  LocalView_p2r5_b05_00_0017476c_ptr2 *object_ptr;
  LocalView_p2r5_b05_00_0017476c_ptr3 *item_ptr;
  GT_STORE_P(frame.slot_2c , (void *) (&frame.slot_30));
  GT_STORE_P(frame.slot_30 , (void *) (&frame.slot_30));
  FUN_003304e0(((void *) value) + 0x20);
  FUN_003e9e74(((void *) value) + 0x18, value2, &frame.slot_30);
  FUN_0033057c(((void *) value) + 0x20);
  if (((void *) (&frame.slot_30)) != ((void *) GT_LOAD_P(LocalView_p2r5_b05_00_0017476c_ptr3, frame.slot_30)))
  {
    cursor = GT_LOAD_P(void, value->voidptr_7c);
    item_ptr = GT_LOAD_P(LocalView_p2r5_b05_00_0017476c_ptr3, frame.slot_30);
    while (1)
    {
      delta = value->s32_80;
      if ((GT_LOAD_P(void, value->voidptr_74) == cursor) && (value->s32_78 == delta))
      {
        item_ptr = GT_LOAD_P(LocalView_p2r5_b05_00_0017476c_ptr3, item_ptr->ptr_0);
      }
      else
      {
        state = delta + (-1);
        delta = delta + 0x1e;
        if ((-1) < state)
        {
          delta = state;
        }
        offset = GenSrem(state, 0x20);
        aux_ptr = cursor + ((delta >> 5) * 4);
        if (((s32) offset) < 0)
        {
          offset = offset + 0x20;
          aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-4));
        }
        if (((1 << (offset & 0x1f)) & (*aux_ptr)) == 0)
        {
          item_ptr = GT_LOAD_P(LocalView_p2r5_b05_00_0017476c_ptr3, item_ptr->ptr_0);
        }
        else
        {
          object_ptr = GT_LOAD_P(LocalView_p2r5_b05_00_0017476c_ptr2, item_ptr->ptr_8);
          if (object_ptr == 0)
          {
            FUN_00257b7c(gen_str_0049ef7c);
            cursor = 0;
          }
          else
          {
            (void) cursor;
          }
          GT_LOAD_FN(Vcall_0017476c_1, GT_LOAD_P(Vtable_0017476c_ptr2, object_ptr->ptr_0)->ptr_108)(object_ptr);
          item_ptr = GT_LOAD_P(LocalView_p2r5_b05_00_0017476c_ptr3, item_ptr->ptr_0);
        }
      }
      if (((void *) (&frame.slot_30)) == ((void *) item_ptr))
        break;
      cursor = GT_LOAD_P(void, value->voidptr_7c);
    }

  }
  FUN_003e9d64(&frame.slot_30);
  return;
}
