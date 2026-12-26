/* GT PSP EBOOT 0x001776e4 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_001776e4(Arg0Object_2fc884 *value)
{
  Frame_001776e4 frame;
  s32 *aux_ptr;
  void *temp_ptr;
  void *cursor;
  Vtable_001776e4_tmp3 *object_ptr;
  u32 result;
  u32 *call_ptr;
  void *data_ptr;
  void *work_ptr;
  thunk_FUN_00257ab8(frame.slot_30, gen_arrs32_004f2ed8);
  do
  {
    work_ptr = (void *) FUN_001775c0(value, frame.slot_30);
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_001776e4_1, frame.slot_30[0]);
    if (work_ptr == 0)
      break;
    if (GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_001776e4_1, frame.slot_30[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049ef7c);
      work_ptr = 0;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_001776e4_1, frame.slot_30[0])->voidptr_0);
    }
    GT_LOAD_FN(Vcall_001776e4_1, object_ptr->ptr_108)(aux_ptr);
    temp_ptr = ((u8 *) GT_LOAD_P(void, value->voidptr_80)) + (-1);
    object_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_80)) + 0x1e);
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) temp_ptr)))
    {
      work_ptr = temp_ptr;
    }
    cursor = (void *) ((__INTPTR_TYPE__) GenSrem((s32) ((__INTPTR_TYPE__) temp_ptr), 0x20));
    call_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_7c)) + ((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 5) * 4));
    if (((s32) ((__INTPTR_TYPE__) cursor)) < 0)
    {
      cursor = cursor + 0x20;
      call_ptr = (u32 *) (((u8 *) call_ptr) + (-4));
    }
  }
  while (((1 << (((u32) ((__UINTPTR_TYPE__) cursor)) & 0x1f)) & (*call_ptr)) != 0);
  result = FUN_00173260(value);
  fn_str_mroottransition_001a7f68(result);
  FUN_001a5570(result);
  value->u8_1b5 = 0;
  FUN_002579ec(frame.slot_30);
  return;
}
