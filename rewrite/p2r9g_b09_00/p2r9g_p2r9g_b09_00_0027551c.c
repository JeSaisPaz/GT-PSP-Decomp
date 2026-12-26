/* GT PSP EBOOT 0x0027551c - leaf helper */
#include "p2r9g_b09_00.h"
void p2r9g_p2r9g_b09_00_0027551c(u32 value, Arg3Object_9fe9d2 *object2, s32 value3, Arg3Object_9fe9d2 *object4)
{
  Frame_0027551c frame;
  s32 state;
  void *aux_ptr;
  LocalView_p2r9g_b09_00_0027551c_ptr *object_ptr;
  s32 offset;
  u32 *temp_ptr;
  void *cursor;
  if (value3 != 0)
  {
    if (value3 != 1)
    {
      return;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027551c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(Vcall_0027551c_1, GT_LOAD_P(Vtable_0027551c_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr);
    if (state != 0)
    {
      offset = state * 4;
      GT_STORE_P(frame.slot_44 , 0);
      GT_STORE_P(frame.slot_40 , 0);
      GT_STORE_P(frame.slot_3c , 0);
      cursor = (void *) FUN_00257c20(offset, 4);
      GT_STORE_P(frame.slot_3c , (void *) (cursor + offset));
      GT_STORE_P(frame.slot_44 , (void *) cursor);
      GT_STORE_P(frame.slot_40 , (void *) cursor);
      FUN_00272aa0(frame.slot_4c);
      FUN_00381af4(cursor, state, frame.slot_4c, frame.slot_4f);
      FUN_002579ec(frame.slot_4c);
      GT_STORE_P(frame.slot_40 , (void *) (offset + GT_LOAD_P(void, frame.slot_44)));
      cursor = 0;
      while (1)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027551c_ptr, object4->ptr_0);
        temp_ptr = GT_LOAD_P(void, frame.slot_44) + (((s32) ((__INTPTR_TYPE__) cursor)) * 4);
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ace38);
        }
        GT_LOAD_FN(Vcall_0027551c_2, GT_LOAD_P(Vtable_0027551c_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_48, object_ptr, cursor);
        if (temp_ptr != (&frame.slot_48))
        {
          FUN_00257ad8(temp_ptr, frame.slot_48);
        }
        FUN_002579ec(&frame.slot_48);
        if (((u32) state) == ((u32) ((__UINTPTR_TYPE__) (cursor + 1))))
          break;
        cursor = cursor + 1;
      }

      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027551c_ptr, object2->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ace38);
        aux_ptr = 0;
      }
      else
      {
        (void) aux_ptr;
      }
      GT_LOAD_FN(Vcall_0027551c_3, GT_LOAD_P(Vtable_0027551c_ptr, object_ptr->ptr_0)->ptr_cc)(object_ptr, value, state, GT_LOAD_P(void, frame.slot_44));
      FUN_003816b0(GT_LOAD_P(void, frame.slot_44), GT_LOAD_P(void, frame.slot_40), &frame.slot_50);
      if (GT_LOAD_P(void, frame.slot_44) == 0)
      {
        return;
      }
      thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_44), ((((u8 *) GT_LOAD_P(void, frame.slot_3c)) - ((u8 *) GT_LOAD_P(void, frame.slot_44))) >> 2) << 2, 4);
      return;
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027551c_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ace38);
    state = 0;
  }
  else
  {
    (void) state;
  }
  GT_LOAD_FN(Vcall_0027551c_3, GT_LOAD_P(Vtable_0027551c_ptr, object_ptr->ptr_0)->ptr_cc)(object_ptr, value, 0, 0);
  return;
}
