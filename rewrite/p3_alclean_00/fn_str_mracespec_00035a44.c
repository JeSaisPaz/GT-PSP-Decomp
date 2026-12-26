/* GT PSP EBOOT 0x00035a44 - leaf helper */
#include "p3_alclean_00.h"
u32 fn_str_mracespec_00035a44(s32 *object, void *object2)
{
  Frame_00035a44 frame;
  u32 result;
  u32 call_result;
  s32 *aux_ptr;
  u8 *temp_ptr;
  u32 *call_ptr;
  u32 out_value;
  u32 status_value;
  u32 op_result;
  u32 computed;
  u32 response;
  u32 outcome;
  u32 return_value;
  FUN_00034fbc(&frame.slot_30, object2);
  if (frame.slot_30 == 0)
  {
    FUN_00257b7c(gen_str_00497bf8);
  }
  result = FUN_00034dc4(frame.slot_30);
  FUN_4202_002579ec(&frame.slot_30);
  FUN_00294c1c(&frame.slot_2c, 4);
  FUN_00294c1c(frame.slot_28, 2);
  call_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0])->voidptr_14);
  call_result = FUN_0012d724(gt_ptr_from_u32(result));
  FUN_00281b1c(&frame.slot_34, call_result);
  if (call_ptr != (&frame.slot_34))
  {
    FUN_70d5_00257ad8(call_ptr, frame.slot_34);
  }
  FUN_002579ec(&frame.slot_34);
  call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0])->voidptr_14)) + 4);
  status_value = FUN_0012d754(gt_ptr_from_u32(result));
  FUN_00281b1c(&frame.slot_38, status_value);
  if (call_ptr != (&frame.slot_38))
  {
    FUN_70d5_00257ad8(call_ptr, frame.slot_38);
  }
  FUN_002579ec(&frame.slot_38);
  if (GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_2c)->voidptr_14) != frame.slot_28)
  {
    FUN_b3b3_00257ad8(GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_2c)->voidptr_14), GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0]));
  }
  FUN_002579ec(frame.slot_28);
  FUN_00294c1c(frame.slot_28, 2);
  call_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0])->voidptr_14);
  op_result = FUN_0012d730(gt_ptr_from_u32(result));
  FUN_00281b1c(&frame.slot_3c, op_result);
  if (call_ptr != (&frame.slot_3c))
  {
    FUN_70d5_00257ad8(call_ptr, frame.slot_3c);
  }
  FUN_002579ec(&frame.slot_3c);
  call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0])->voidptr_14)) + 4);
  computed = FUN_0012d760(gt_ptr_from_u32(result));
  FUN_00281b1c(&frame.slot_40, computed);
  if (call_ptr != (&frame.slot_40))
  {
    FUN_70d5_00257ad8(call_ptr, frame.slot_40);
  }
  FUN_002579ec(&frame.slot_40);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_2c)->voidptr_14)) + 4);
  if (((void *) aux_ptr) != frame.slot_28)
  {
    FUN_b3b3_00257ad8(aux_ptr, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0]));
  }
  FUN_002579ec(frame.slot_28);
  FUN_00294c1c(frame.slot_28, 2);
  call_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0])->voidptr_14);
  response = FUN_0012d73c(gt_ptr_from_u32(result));
  FUN_00281b1c(&frame.slot_44, response);
  if (call_ptr != (&frame.slot_44))
  {
    FUN_70d5_00257ad8(call_ptr, frame.slot_44);
  }
  FUN_002579ec(&frame.slot_44);
  call_ptr = (u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0])) + 20)))) + 4);
  outcome = FUN_0012d76c(gt_ptr_from_u32(result));
  FUN_00281b1c(&frame.slot_48, outcome);
  if (call_ptr != (&frame.slot_48))
  {
    FUN_70d5_00257ad8(call_ptr, frame.slot_48);
  }
  FUN_002579ec(&frame.slot_48);
  aux_ptr = (s32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_2c)) + 20)))) + 8);
  if (((void *) aux_ptr) != frame.slot_28)
  {
    FUN_b3b3_00257ad8(aux_ptr, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0]));
  }
  FUN_002579ec(frame.slot_28);
  FUN_00294c1c(frame.slot_28, 2);
  call_ptr = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0])) + 20)));
  return_value = FUN_0012d748(gt_ptr_from_u32(result));
  FUN_00281b1c(&frame.slot_4c, return_value);
  if (call_ptr != (&frame.slot_4c))
  {
    FUN_70d5_00257ad8(call_ptr, frame.slot_4c);
  }
  FUN_002579ec(&frame.slot_4c);
  temp_ptr = (GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0])) + 20)))) + 4;
  out_value = FUN_0012d778(gt_ptr_from_u32(result));
  FUN_00281b1c(&frame.slot_50, out_value);
  if (((void *) temp_ptr) != (&frame.slot_50))
  {
    FUN_70d5_00257ad8(temp_ptr, frame.slot_50);
  }
  FUN_002579ec(&frame.slot_50);
  aux_ptr = (s32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_2c)) + 20)))) + 0xc);
  if (((void *) aux_ptr) != frame.slot_28)
  {
    FUN_b3b3_00257ad8(aux_ptr, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_28[0]));
  }
  FUN_002579ec(frame.slot_28);
  if (((void *) object) != (&frame.slot_2c))
  {
    FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00035a44_1, frame.slot_2c));
  }
  return FUN_002579ec(&frame.slot_2c);
}
