/* GT PSP EBOOT 0x0024feb0 - leaf helper */
#include "p2r9g_b09_00.h"
void fn_str_stmember_0024feb0(Arg0Object_0b9b79 *value, u32 *object2)
{
  Frame_0024feb0 frame;
  LocalView_p2r9g_b09_00_0024feb0_tmp *object_ptr;
  u32 result;
  LocalView_p2r9g_b09_00_0024feb0_ptr *item_ptr;
  u32 *aux_ptr;
  LocalView_p2r9g_b09_00_0024feb0_tmp3 *node_ptr;
  LocalView_p2r9g_b09_00_0024feb0_tmp4 *record_ptr;
  s32 state;
  void *temp_ptr;
  void *call_ptr;
  state = value->s32_4c;
  GT_STORE_P(frame.slot_44 , 0);
  record_ptr = (LocalView_p2r9g_b09_00_0024feb0_tmp4 *) ((__INTPTR_TYPE__) (state * 8));
  GT_STORE_P(frame.slot_40 , 0);
  GT_STORE_P(frame.slot_3c , 0);
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_tmp3, value->ptr_44);
  call_ptr = (void *) FUN_9d48_00257c20(record_ptr, 4);
  GT_STORE_P(frame.slot_3c , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) record_ptr))));
  GT_STORE_P(frame.slot_4c , (void *) gen_arru8_00570fdc);
  GT_STORE_P(frame.slot_44 , (void *) call_ptr);
  GT_STORE_P(frame.slot_40 , (void *) call_ptr);
  thunk_FUN_00257ab8(frame.slot_48, gen_arrs32_004f2ed8);
  FUN_00419a98(call_ptr, state, &frame.slot_4c, frame.slot_4e);
  FUN_002579ec(frame.slot_48);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_4c) + (-0xc));
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_4c), gen_arru32_00570fd0))
  {
    FUN_0038142c(aux_ptr, &frame.slot_4f);
  }
  GT_STORE_P(frame.slot_40 , (LocalView_p2r9g_b09_00_0024feb0_ptr *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) record_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44))))));
  if ((((void *) value) + 0x3c) != node_ptr)
  {
    do
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_tmp, node_ptr->ptr_14);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab594);
      }
      FUN_422e_003815e0((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44)) + (object_ptr->s32_14 * 8)), (void *) (((u8 *) GT_LOAD_P(void, node_ptr->voidptr_10)) + 4));
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_tmp, node_ptr->ptr_14);
      object_ptr = (void *) record_ptr;
      if (record_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab594);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_tmp, node_ptr->ptr_14);
      }
      record_ptr = (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44)) + (record_ptr->s32_14 * 8)) + 4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab594);
      }
      if (((void *) record_ptr) != (&object_ptr->u32_c))
      {
        FUN_00257ad8(record_ptr, object_ptr->u32_c);
      }
      node_ptr = (void *) thunk_FUN_0035b100(node_ptr);
    }
    while (((void *) node_ptr) != (((void *) value) + 0x3c));
  }
  object_ptr = 0;
  if (0 < state)
  {
    node_ptr = 0;
    while (1)
    {
      object_ptr = ((void *) object_ptr) + 1;
      result = FUN_00325e00(*object2, *((s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44)))))), *((u32 *) (void *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44)) + (u32) (__UINTPTR_TYPE__) node_ptr)))))) + (-0xc))));
      *object2 = result;
      item_ptr = (void *) GT_LOAD_P(s32, *((GT_PTR32(s32) *) (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44)) + (u32) (__UINTPTR_TYPE__) node_ptr))) + 4)));
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab548);
      }
      GT_LOAD_FN(Vcall_0024feb0_1, GT_LOAD_P(Vtable_0024feb0_ptr, item_ptr->ptr_0)->ptr_158)(item_ptr, object2);
      if (((u32) state) == ((u32) ((__UINTPTR_TYPE__) object_ptr)))
        break;
      node_ptr = (LocalView_p2r9g_b09_00_0024feb0_tmp3 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object_ptr)) * 8));
    }

  }
  FUN_00419a0c(GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44), GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_40), &frame.slot_50);
  if (GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44) != 0)
  {
    thunk_FUN_00331254(GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44), ((((u8 *) GT_LOAD_P(void, frame.slot_3c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024feb0_ptr, frame.slot_44))) >> 3) << 3, 4);
  }
  return;
}
