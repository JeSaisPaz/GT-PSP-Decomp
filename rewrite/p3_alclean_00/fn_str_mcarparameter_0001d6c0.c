/* GT PSP EBOOT 0x0001d6c0 - leaf helper */
#include "p3_alclean_00.h"
void fn_str_mcarparameter_0001d6c0(u32 value, s32 value2, void *value3)
{
  u64 code;
  Frame_0001d6c0 frame;
  s32 *aux_ptr;
  LocalView_p3_alclean_00_0001d6c0_tmp *object_ptr;
  u8 *temp_ptr;
  void *call_ptr;
  void *cursor;
  void *data_ptr;
  LocalView_p3_alclean_00_0001d6c0_ptr3 *item_ptr;
  u32 offset;
  Vtable_0001d6c0_ptr3 *node_ptr;
  s32 result;
  void *work_ptr;
  (void) value;
  if (value2 < 1)
  {
    return;
  }
  GT_STORE_P(frame.slot_40 , value3);
  FUN_00294a70(&frame.slot_60);
  offset = 0;
  FUN_00294674(&frame.slot_5c, GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_40));
  while (1)
  {
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_5c);
    if (GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_5c) == 0)
    {
      FUN_00257b7c(gen_str_00495660);
      object_ptr = 0;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_5c))[5]);
    }
    aux_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_5c);
    if (((u32) ((GT_LOAD_P(u8, item_ptr->ptr_18) - ((u8 *) object_ptr)) >> 2)) <= offset)
      break;
    if (GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_5c) == 0)
    {
      FUN_00257b7c(gen_str_00495660);
      object_ptr = 0;
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(Vtable_0001d6c0_ptr3, GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_5c)->ptr_0);
    }
    GT_LOAD_FN(Vcall_0001d6c0_1, node_ptr->ptr_84)(&frame.slot_64, aux_ptr, offset);
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_64);
    if (GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_64) == 0)
    {
      FUN_00257b7c(gen_str_004955ec);
      object_ptr = 0;
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(Vtable_0001d6c0_ptr3, GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_64)->ptr_0);
    }
    code = GT_LOAD_FN(Vcall_0001d6c0_2, node_ptr->ptr_50)(item_ptr);
    FUN_002579ec(&frame.slot_64);
    FUN_000a39ac(frame.slot_54, 0);
    FUN_00053ee4(&frame.slot_58, frame.slot_54, 0);
    result = frame.slot_58;
    if (frame.slot_58 == 0)
    {
      FUN_00257b7c(gen_str_004955dc);
    }
    work_ptr = FUN_00050678(result);
    FUN_000a18a4(work_ptr, 0, (u32) code, (u32) (code >> 32));
    FUN_000a2fb4(work_ptr);
    object_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_tmp, frame.slot_60);
    if (GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_tmp, frame.slot_60) == 0)
    {
      FUN_00257b7c(gen_str_00495660);
    }
    call_ptr = GT_LOAD_P(u8, object_ptr->ptr_18);
    if (call_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
    {
      fn_str_vector_m_insert_aux_0038603c(((void *) object_ptr) + 0x14, call_ptr, &frame.slot_58);
    }
    else
    {
      cursor = 0;
      if (call_ptr != 0)
      {
        thunk_FUN_e187_00272abc(call_ptr, &frame.slot_58);
        cursor = GT_LOAD_P(u8, object_ptr->ptr_18);
      }
      GT_STORE_P(object_ptr->ptr_18 , cursor + 4);
    }
    FUN_4202_002579ec(&frame.slot_58);
    FUN_000a3548(frame.slot_54);
    offset = offset + 1;
  }

  thunk_FUN_00257a78(frame.slot_68, &frame.slot_60);
  if (value2 != 1)
  {
    item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_40)->voidptr_4);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004955ec);
    }
    /* lw v1,(node): the call reads the object's own vtable */
    node_ptr = GT_LOAD_P(Vtable_0001d6c0_ptr3, item_ptr->ptr_0);
    object_ptr = (void *) GT_LOAD_FN(Vcall_0001d6c0_3, node_ptr->ptr_3c)(item_ptr);
    work_ptr = 0;
    if (object_ptr == 0)
      goto label_1;
  }
  work_ptr = (void *) 1;
  label_1:
  FUN_0001d558(frame.slot_68, gt_u32_from_ptr((const void *)gen_func_0001d2f8), work_ptr);

  FUN_002579ec(frame.slot_68);
  offset = 0;
  while (1)
  {
    object_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_tmp, frame.slot_60);
    if (GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_tmp, frame.slot_60) == 0)
    {
      FUN_00257b7c(gen_str_00495660);
      call_ptr = 0;
    }
    else
    {
      call_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_tmp, frame.slot_60)->voidptr_14);
    }
    if (((u32) ((GT_LOAD_P(u8, object_ptr->ptr_18) - ((u8 *) call_ptr)) >> 2)) <= offset)
      break;
    if (GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_tmp, frame.slot_60) == 0)
    {
      FUN_00257b7c(gen_str_00495660);
      object_ptr = 0;
    }
    else
    {
      object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_tmp, frame.slot_60)->voidptr_14);
    }
    FUN_000507c4(&frame.slot_6c, ((void *) object_ptr) + (offset * 4));
    result = frame.slot_6c;
    if (frame.slot_6c == 0)
    {
      FUN_00257b7c(gen_str_004955dc);
    }
    work_ptr = FUN_00050678(result);
    FUN_4202_002579ec(&frame.slot_6c);
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_5c);
    if (GT_LOAD_P(LocalView_p3_alclean_00_0001d6c0_ptr3, frame.slot_5c) == 0)
    {
      FUN_00257b7c(gen_str_00495660);
    }
    code = FUN_4202_000a1ee0(work_ptr);
    FUN_1eba_00259ee8(&frame.slot_70, 0, (u32) code, (u32) (code >> 32));
    temp_ptr = ((u8 *) GT_LOAD_P(void, item_ptr->voidptr_14)) + (offset * 4);
    if (((void *) temp_ptr) != (&frame.slot_70))
    {
      FUN_70d5_00257ad8(temp_ptr, frame.slot_70);
    }
    FUN_002579ec(&frame.slot_70);
    offset = offset + 1;
  }

  FUN_002579ec(&frame.slot_5c);
  FUN_002579ec(&frame.slot_60);
  return;
}
