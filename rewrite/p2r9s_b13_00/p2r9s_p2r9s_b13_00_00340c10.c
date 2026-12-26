/* GT PSP EBOOT 0x00340c10 - leaf helper */
#include "p2r9s_b13_00.h"
void p2r9s_p2r9s_b13_00_00340c10(Arg0Object_b7c538 *value, u32 value2, u32 value3, s32 value4, s32 value5)
{
  Frame_00340c10 frame;
  s8 state;
  LocalView_p2r9s_b13_00_00340c10_ptr *object_ptr;
  LocalView_p2r9s_b13_00_00340c10_tmp *item_ptr;
  u32 result;
  LocalView_p2r9s_b13_00_00340c10_ptr2 *node_ptr;
  s32 word;
  s32 status;
  u64 call_result;
  u8 *aux_ptr;
  s32 mode;
  s32 flag;
  (void) value2;
  (void) value3;
  if (value5 != 0x58)
  {
    return;
  }
  object_ptr = (void *) FUN_00328b18(((void *) value) + 0xcc, 0x50, 0x10);
  if (object_ptr != 0)
  {
    FUN_0033b478(object_ptr);
  }
  FUN_0033a7fc(object_ptr, value4 + 8);
  aux_ptr = ((void *) value) + 0x8dc;
  object_ptr->u16_c = 0xffff;
  object_ptr->u16_e = 0xffff;
  object_ptr->u16_28 = 0;
  object_ptr->u16_2a = 0;
  object_ptr->u16_8 = 0xffff;
  object_ptr->u16_a = 0xffff;
  flag = thunk_FUN_0033ae18(aux_ptr, object_ptr->u16_0);
  if (flag != 0)
  {
    FUN_00328e7c(((void *) value) + 0xcc, object_ptr);
    return;
  }
  if (((s8) object_ptr->u16_4) == '\0')
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_tmp, object_ptr->ptr_38);
    status = object_ptr->s32_3c;
    call_result = GT_LOAD_FN(Vcall_00340c10_1, GT_LOAD_P(Vtable_00340c10_obj1, ((LocalView_p2r9s_b13_00_00340c10_obj1 *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_ptr2, value->ptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2r9s_b13_00_00340c10_obj1 *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_ptr2, value->ptr_b0)));
    if (((u32) ((s32) call_result)) == ((u32) ((__UINTPTR_TYPE__) item_ptr)))
    {
      if (((s32) (((u64) call_result) >> 0x20)) == status)
        goto label_1;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_tmp, value->ptr_944);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_tmp, value->ptr_944);
    }
    if (item_ptr != 0)
      goto label_1;
    call_result = GT_LOAD_FN(Vcall_00340c10_1, GT_LOAD_P(Vtable_00340c10_obj1, ((LocalView_p2r9s_b13_00_00340c10_obj1 *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_ptr2, value->ptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2r9s_b13_00_00340c10_obj1 *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_ptr2, value->ptr_b0)));
    item_ptr = (void *) FUN_0033b098(aux_ptr, 0, (s32) call_result, (s32) (call_result >> 32));
    if (item_ptr != 0)
    {
      if ((item_ptr->u32_4c <= object_ptr->u32_4c) && ((item_ptr->u32_4c != object_ptr->u32_4c) || (item_ptr->u32_48 <= object_ptr->u32_48)))
      {
        FUN_0033b478(frame.slot_78);
        FUN_00332018(frame.slot_80, 0, 0x58);
        FUN_6c6e_0033a7fc(frame.slot_78, item_ptr);
        FUN_0033ca74(value, object_ptr->u16_0, 8, frame.slot_80, 0x58, 1);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_ptr2, value->ptr_b0);
        goto label_2;
      }
    }
    object_ptr->u16_28 = 1;
    object_ptr->u16_2a = 0;
  }
  else
  {
    label_1:
    object_ptr->u16_28 = 4;

    object_ptr->u16_2a = 0;
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_ptr2, value->ptr_b0);
  label_2:
  result = GT_LOAD_FN(Vcall_00340c10_2, GT_LOAD_P(Vtable_00340c10_ptr2, node_ptr->ptr_0)->ptr_84)(node_ptr, 0, ((void *) object_ptr) + 0x12, 0);

  object_ptr->u32_8 = result;
  FUN_0033ae94(aux_ptr, object_ptr);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_tmp, object_ptr->ptr_38);
  mode = object_ptr->s32_3c;
  call_result = GT_LOAD_FN(Vcall_00340c10_1, GT_LOAD_P(Vtable_00340c10_obj1, ((LocalView_p2r9s_b13_00_00340c10_obj1 *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_ptr2, value->ptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2r9s_b13_00_00340c10_obj1 *) GT_LOAD_P(LocalView_p2r9s_b13_00_00340c10_ptr2, value->ptr_b0)));
  if (((u32) ((s32) call_result)) == ((u32) ((__UINTPTR_TYPE__) item_ptr)))
  {
    if (((s32) (((u64) call_result) >> 0x20)) == mode)
    {
      value->u32_93c = (u32) object_ptr->u16_0;
      object_ptr->u16_8 = 0xffff;
      object_ptr->u16_a = 0xffff;
      state = (s8) object_ptr->u16_4;
    }
    else
    {
      state = (s8) object_ptr->u16_4;
    }
  }
  else
  {
    state = (s8) object_ptr->u16_4;
  }
  if (state != '\0')
  {
    value->u8_b7 = 1;
    FUN_0033e710(value, 1);
  }
  FUN_0033c2ac(value);
  return;
}
