/* GT PSP EBOOT 0x000028b0 - leaf helper */
#include "p2r9s_b00_00.h"
void fn_str_strecord_000028b0(u8 *object, u32 value2, s32 value3, Arg3Object_451ebd *object4)
{
  Frame_000028b0 frame;
  u8 word;
  u8 value;
  u8 data_word;
  s32 state;
  s32 field_value;
  LocalView_p2r9s_b00_00_000028b0_ptr *object_ptr;
  s32 raw_word;
  s32 bits;
  s32 offset;
  s32 code_word;
  s32 delta;
  LocalView_p2r9s_b00_00_000028b0_ptr2 *item_ptr;
  s32 status;
  LocalView_p2r9s_b00_00_000028b0_ptr3 *node_ptr;
  u64 result;
  u64 call_result;
  if (7 < value3)
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, object4->ptr_0);
    GT_STORE_P(frame.slot_3c , (void *) object);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00493da8);
      state = 0;
    }
    else
    {
      (void) state;
    }
    frame.slot_40 = GT_LOAD_FN(Vcall_000028b0_1, GT_LOAD_P(Vtable_000028b0_ptr3, node_ptr->ptr_0)->ptr_30)(node_ptr);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, object4->ptr_4);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00493da8);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(Vcall_000028b0_1, GT_LOAD_P(Vtable_000028b0_ptr3, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, object4->ptr_8);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00493da8);
    }
    result = GT_LOAD_FN(Vcall_000028b0_2, GT_LOAD_P(Vtable_000028b0_ptr3, node_ptr->ptr_0)->ptr_50)(node_ptr);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, object4->ptr_c);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00493da8);
    }
    frame.slot_44 = GT_LOAD_FN(Vcall_000028b0_1, GT_LOAD_P(Vtable_000028b0_ptr3, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, object4->ptr_10);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00493da8);
      delta = 0;
    }
    else
    {
      (void) delta;
    }
    frame.slot_48 = GT_LOAD_FN(Vcall_000028b0_1, GT_LOAD_P(Vtable_000028b0_ptr3, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, object4->ptr_14);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00493da8);
      delta = 0;
    }
    else
    {
      (void) delta;
    }
    frame.slot_4c = GT_LOAD_FN(Vcall_000028b0_1, GT_LOAD_P(Vtable_000028b0_ptr3, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, object4->ptr_18);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00493da8);
      delta = 0;
    }
    else
    {
      (void) delta;
    }
    frame.slot_50 = GT_LOAD_FN(Vcall_000028b0_1, GT_LOAD_P(Vtable_000028b0_ptr3, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, object4->ptr_1c);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00493da8);
      delta = 0;
    }
    else
    {
      (void) delta;
    }
    call_result = GT_LOAD_FN(Vcall_000028b0_2, GT_LOAD_P(Vtable_000028b0_ptr3, node_ptr->ptr_0)->ptr_40)(node_ptr);
    FUN_00253854(frame.slot_5c, value2);
    if (GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, frame.slot_5c[0]) == 0)
    {
      FUN_00257b7c(gen_str_00493dd8);
      node_ptr = 0;
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, frame.slot_5c[0])->voidptr_1c);
    }
    if (node_ptr == 0)
    {
      if (GT_LOAD_P(LocalView_p2r9s_b00_00_NestedView_000028b0_2, GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, frame.slot_5c[0])->ptr_18) == 0)
      {
        FUN_00257b7c(gen_str_00493dbc);
        node_ptr = 0;
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b00_00_NestedView_000028b0_2, GT_LOAD_P(LocalView_p2r9s_b00_00_000028b0_ptr3, frame.slot_5c[0])->ptr_18)->voidptr_c);
      }
    }
    FUN_002579ec(frame.slot_5c);
    delta = 9;
    if (frame.slot_40 != 0)
    {
      node_ptr = ((void *) node_ptr) + 0xf0;
    }
    status = 10;
    offset = 0;
    object_ptr = (void *) node_ptr;
    do
    {
      if ((object_ptr->s32_0 == ((s32) result)) && (object_ptr->s32_4 == ((s32) (((u64) result) >> 0x20))))
      {
        delta = offset;
      }
      if ((offset < status) && (object_ptr->s32_8 < state))
      {
        status = offset;
      }
      offset = offset + 1;
      object_ptr = ((void *) object_ptr) + 0x18;
    }
    while (offset != 10);
    offset = -1;
    if (status <= delta)
    {
      if (status < delta)
      {
        item_ptr = (LocalView_p2r9s_b00_00_000028b0_ptr2 *) (((u8 *) (((void *) node_ptr) + ((delta * 6) * 4))) + (-16));
        object_ptr = ((void *) node_ptr) + ((delta * 6) * 4);
        do
        {
          field_value = ((u32 *) item_ptr)[-2];
          raw_word = ((u32 *) item_ptr)[-1];
          bits = item_ptr->s32_8;
          code_word = item_ptr->s32_c;
          offset = item_ptr->s32_4;
          word = item_ptr->u8_5;
          value = item_ptr->u8_6;
          data_word = item_ptr->u8_7;
          delta = delta + (-1);
          object_ptr->s32_8 = item_ptr->s32_0;
          item_ptr = ((void *) item_ptr) + (-24);
          object_ptr->s32_0 = field_value;
          object_ptr->s32_4 = raw_word;
          object_ptr->s8_c = (s8) offset;
          object_ptr->u8_d = word;
          object_ptr->u8_e = value;
          object_ptr->u8_f = data_word;
          object_ptr->s32_10 = bits;
          object_ptr->s32_14 = code_word;
          object_ptr = ((void *) object_ptr) + (-24);
        }
        while (status < delta);
      }
      node_ptr = (LocalView_p2r9s_b00_00_000028b0_ptr3 *) (((u8 *) node_ptr) + ((status * 6) * 4));
      node_ptr->u64_10 = call_result;
      node_ptr->s32_8 = state;
      node_ptr->u64_0 = result;
      node_ptr->s8_c = (s8) frame.slot_44;
      node_ptr->s8_d = (s8) frame.slot_48;
      node_ptr->s8_e = (s8) frame.slot_4c;
      node_ptr->s8_f = (s8) frame.slot_50;
      offset = status;
    }
    FUN_00281b1c(&frame.slot_60, offset);
    if (((void *) GT_LOAD_P(u8, frame.slot_3c)) != (&frame.slot_60))
    {
      FUN_00257ad8(GT_LOAD_P(u8, frame.slot_3c), frame.slot_60);
    }
    FUN_002579ec(&frame.slot_60);
  }
  return;
}
