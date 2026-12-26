/* GT PSP EBOOT 0x00257070 - leaf helper */
#include "p2_b09_00.h"
void fn_str_strecord_00257070(Arg0Object_7e4503 *value, Arg1Object_27cd1b *object2, Arg2Object_b7a5da *object3)
{
  Frame_00257070 frame;
  s32 offset;
  u32 state;
  s32 result;
  u32 call_result;
  u32 out_value;
  LocalView_p2_b09_00_00257070_ptr *object_ptr;
  LocalView_p2_b09_00_00257070_ptr2 *item_ptr;
  FnPtr_00257070_ptr3 word;
  u32 delta;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr2, object3->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004abb14);
  }
  offset = GT_LOAD_FN(Vcall_00257070_1, GT_LOAD_P(Vtable_00257070_ptr, object_ptr->ptr_0)->ptr_78)(object_ptr);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr2, object3->ptr_0);
  if (offset == 0)
  {
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004abb14);
      offset = 0;
    }
    else
    {
      (void) offset;
    }
    offset = GT_LOAD_FN(Vcall_00257070_1, GT_LOAD_P(Vtable_00257070_ptr, object_ptr->ptr_0)->ptr_d4)(object_ptr);
    if (offset != 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr2, object3->ptr_0);
      word = GT_LOAD_FN(FnPtr_00257070_ptr3, GT_LOAD_P(Vtable_00257070_object2, object2->ptr_0)->ptr_e0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004abb14);
      }
      call_result = GT_LOAD_FN(Vcall_00257070_2, GT_LOAD_P(Vtable_00257070_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, 0);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr2, object3->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004abb14);
      }
      out_value = GT_LOAD_FN(Vcall_00257070_3, GT_LOAD_P(Vtable_00257070_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
      (*word)(object2, 0, call_result, out_value);
    }
  }
  else
  {
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004abb14);
      offset = 0;
    }
    else
    {
      (void) offset;
    }
    state = GT_LOAD_FN(Vcall_00257070_3, GT_LOAD_P(Vtable_00257070_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr);
    if (value->u32_3c < state)
    {
      state = value->u32_3c;
    }
    if (state != 0)
    {
      GT_STORE_P(frame.slot_40 , (void *) (&value->ptr_38));
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr, value->ptr_38);
      delta = 0;
      while (1)
      {
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_004abb04);
          offset = 0;
        }
        else
        {
          (void) offset;
        }
        result = GT_LOAD_FN(Vcall_00257070_1, GT_LOAD_P(Vtable_00257070_ptr, object_ptr->ptr_0)->ptr_120)(object_ptr);
        offset = object2->s32_1c;
        if (object2->s32_1c == 0)
        {
          if (GT_LOAD_P(LocalView_p2_b09_00_NestedView_00257070_1, object2->ptr_18) == 0)
          {
            FUN_00257b7c(gen_str_004abb0c);
            offset = 0;
          }
          else
          {
            offset = GT_LOAD_P(LocalView_p2_b09_00_NestedView_00257070_1, object2->ptr_18)->s32_c;
          }
        }
        FUN_7a4f_00253b54(frame.slot_4c, GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr, frame.slot_40), &object2->ptr_18, offset + (delta * result));
        object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr, frame.slot_4c[0]);
        if (GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr, frame.slot_4c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004abbb4);
          offset = 0;
        }
        else
        {
          offset = GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr, frame.slot_4c[0])->u32_0;
        }
        item_ptr = GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr2, object3->ptr_0);
        word = GT_LOAD_FN(FnPtr_00257070_ptr3, GT_LOAD_P(Vtable_00257070_ptr, object_ptr->ptr_0)->ptr_f4);
        if (item_ptr == 0)
        {
          FUN_00257b7c(gen_str_004abb14);
        }
        GT_LOAD_FN(Vcall_00257070_4, GT_LOAD_P(Vtable_00257070_ptr2, item_ptr->ptr_0)->ptr_84)(frame.slot_50, item_ptr, delta);
        (*word)(object_ptr, frame.slot_50, 0, 0);
        FUN_002579ec(frame.slot_50);
        FUN_002579ec(frame.slot_4c);
        if (state == (delta + 1))
          break;
        object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00257070_ptr, value->ptr_38);
        delta = delta + 1;
      }

    }
  }
  return;
}
