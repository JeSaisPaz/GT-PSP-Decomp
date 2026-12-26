/* GT PSP EBOOT 0x0024f9ac - leaf helper */
#include "p2r9g_b09_00.h"
u32 fn_str_stmember_0024f9ac(Arg0Object_3f43ad *value, u32 value2)
{
  Frame_0024f9ac frame;
  LocalView_p2r9g_b09_00_0024f9ac_ptr *object_ptr;
  LocalView_p2r9g_b09_00_0024f9ac_tmp *item_ptr;
  u32 result;
  s32 offset;
  LocalView_p2r9g_b09_00_0024f9ac_tmp4 *node_ptr;
  u32 call_result;
  s32 state;
  Vtable_0024f9ac_tmp *record_ptr;
  s32 status;
  state = value->s32_4c;
  GT_STORE_P(frame.slot_44 , 0);
  offset = state * 4;
  GT_STORE_P(frame.slot_40 , 0);
  GT_STORE_P(frame.slot_3c , 0);
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp4, value->ptr_44);
  item_ptr = (void *) FUN_00257c20(offset, 4);
  GT_STORE_P(frame.slot_3c , (void *) (((void *) item_ptr) + offset));
  GT_STORE_P(frame.slot_44 , (void *) item_ptr);
  GT_STORE_P(frame.slot_40 , (void *) item_ptr);
  FUN_00257ab8(frame.slot_4c, gen_arrs32_004f2ed8);
  FUN_004193f0(item_ptr, state, frame.slot_4c, frame.slot_4f);
  FUN_002579ec(frame.slot_4c);
  GT_STORE_P(frame.slot_40 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_44)) + offset));
  for (; (((void *) value) + 0x3c) != node_ptr; node_ptr = (void *) thunk_FUN_0035b100(node_ptr))
  {
    item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_14);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab594);
    }
    item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_44)) + (item_ptr->s32_14 * 4));
    if (((void *) item_ptr) != (&node_ptr->u32_14))
    {
      FUN_00257ad8(item_ptr, node_ptr->u32_14);
    }
  }

  value->u32_54 = 1;
  call_result = 0;
  if (0 < state)
  {
    node_ptr = 0;
    do
    {
      item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_44)) + (u32) (((s32) ((__INTPTR_TYPE__) node_ptr)) * 4))));
      if (item_ptr == 0)
      {
        FUN_70d5_00257b7c(gen_str_004ab594, 0xc);
      }
      thunk_FUN_6c6e_0024ea98(&frame.slot_48, ((void *) item_ptr) + 0xc);
      item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_44)) + (u32) (((s32) ((__INTPTR_TYPE__) node_ptr)) * 4))));
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab594);
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48);
      if (GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004ab548);
      }
      result = FUN_0024e7e8(object_ptr, call_result);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48);
      item_ptr->u32_10 = result;
      if (GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004ab548);
        item_ptr = 0;
      }
      else
      {
        record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48)->voidptr_0);
      }
      call_result = GT_LOAD_FN(Vcall_0024f9ac_1, record_ptr->ptr_15c)(object_ptr, call_result);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48);
      if (GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004ab548);
      }
      status = GT_LOAD_FN(Vcall_0024f9ac_3, GT_LOAD_P(Vtable_0024f9ac_ptr, object_ptr->ptr_0)->ptr_124)(object_ptr);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48);
      if (value->s32_54 < status)
      {
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48) == 0)
        {
          FUN_00257b7c(gen_str_004ab548);
        }
        record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_ptr, frame.slot_48)))[0]);
        result = GT_LOAD_FN(Vcall_0024f9ac_2, record_ptr->ptr_124)(object_ptr);
        value->u32_54 = result;
      }
      node_ptr = ((void *) node_ptr) + 1;
      FUN_002579ec(&frame.slot_48);
    }
    while (((u32) state) != ((u32) ((__UINTPTR_TYPE__) node_ptr)));
  }
  call_result = FUN_0024e7e8(value, call_result);
  value->u32_50 = call_result;
  call_result = FUN_0024e824(value, value2);
  FUN_004193ac(GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_44), GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_40), &frame.slot_50);
  if (GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_44) != 0)
  {
    thunk_FUN_00331254(GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_44), ((((u8 *) GT_LOAD_P(void, frame.slot_3c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f9ac_tmp, frame.slot_44))) >> 2) << 2, 4);
  }
  return call_result;
}
