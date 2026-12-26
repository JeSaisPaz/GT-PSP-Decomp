/* GT PSP EBOOT 0x002fb7e0 - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fb7e0(Arg0Object_c080ea *value, void *value2, s32 value3, u32 value4, u32 value5, Arg5Object_5f8e73 *object6)
{
  Frame_002fb7e0 frame;
  LocalView_p2r9g_b11_01_002fb7e0_fval *object_ptr;
  u32 result;
  LocalView_p2r9g_b11_01_002fb7e0_ptr *item_ptr;
  LocalView_p2r9g_b11_01_002fb7e0_fval *node_ptr;
  void *aux_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  u64 call_result;
  object_ptr = (void *) FUN_003a8230(value4);
  frame.slot_a4 = GenNegF(object_ptr->f32_0);
  frame.slot_a0 = GenNegF(object_ptr->f32_4);
  frame.slot_9c = GenNegF(object_ptr->f32_8);
  frame.slot_98 = object_ptr->f32_c;
  frame.slot_c0 = FUN_3db4_003a8270(((void *) value) + 0x20, value5);
  frame.slot_40 = frame.slot_c0;
  frame.slot_b8 = FUN_003a825c(&frame.slot_a4, &frame.slot_c0);
  item_ptr = (LocalView_p2r9g_b11_01_002fb7e0_ptr *) ((__INTPTR_TYPE__) (((u64) frame.slot_b8) >> 0x20));
  frame.slot_40 = frame.slot_b8;
  FUN_776c_003a8428(&frame.slot_94, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
  FUN_7637_003a8284(&frame.slot_b0, (u32) frame.slot_b8, &frame.slot_94);
  frame.slot_d0 = FUN_003a8248(&frame.slot_a4, value);
  frame.slot_40 = frame.slot_d0;
  frame.slot_40 = FUN_00441e94(&frame.slot_d0, &frame.slot_b0);
  GT_STORE_P(frame.slot_c8 , (LocalView_p2r9g_b11_01_002fb7e0_fval *) gt_ptr_from_u32((u32) frame.slot_40));
  node_ptr = (LocalView_p2r9g_b11_01_002fb7e0_fval *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fb7e0_fval, frame.slot_c8))[1]);
  object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fb7e0_fval, frame.slot_c8)->voidptr_0);
  factor_f = node_ptr->f32_c;
  time_f = object_ptr->f32_c;
  scale_f = object_ptr->f32_0;
  value_f = object_ptr->f32_4;
  ratio_f = object_ptr->f32_8;
  delta_f = node_ptr->f32_0;
  weight_f = node_ptr->f32_4;
  rate_f = node_ptr->f32_8;
  frame.slot_94 = GenAddF(GenAddF(GenSubF(GenMulF(value_f, rate_f), GenMulF(ratio_f, weight_f)), GenMulF(scale_f, factor_f)), GenMulF(time_f, delta_f));
  frame.slot_90 = GenAddF(GenAddF(GenSubF(GenMulF(ratio_f, delta_f), GenMulF(scale_f, rate_f)), GenMulF(value_f, factor_f)), GenMulF(time_f, weight_f));
  frame.slot_88 = GenSubF(GenSubF(GenSubF(GenMulF(time_f, factor_f), GenMulF(scale_f, delta_f)), GenMulF(value_f, weight_f)), GenMulF(ratio_f, rate_f));
  frame.slot_8c = GenAddF(GenAddF(GenSubF(GenMulF(scale_f, weight_f), GenMulF(value_f, delta_f)), GenMulF(ratio_f, factor_f)), GenMulF(time_f, rate_f));
  FUN_00442184(frame.slot_84, &frame.slot_94, (u32) (frame.slot_40 >> 0x20));
  GT_STORE_P(frame.slot_dc , (void *) ((GT_LOAD_P(void, value->voidptr_d8) + (value3 * 0x200)) + 0x80));
  aux_ptr = (LocalView_p2r9g_b11_01_NestedView_002fb7e0_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fb7e0_2, frame.slot_dc)) + ((GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fb7e0_2, frame.slot_dc)->u32_1fc & 0xf0)));
  if (aux_ptr != GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fb7e0_2, frame.slot_dc))
  {
    do
    {
      result = FUN_00441d84(&frame.slot_dc);
      call_result = FUN_00441f1c(frame.slot_84, result);
      frame.slot_d8 = call_result;
      frame.slot_40 = call_result;
      FUN_00442a5c(value2, (s32) call_result, (s32) (((u64) call_result) >> 0x20));
      GT_STORE_P(frame.slot_dc , (LocalView_p2r9g_b11_01_NestedView_002fb7e0_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fb7e0_2, frame.slot_dc)) + 16));
      value2 = ((u8 *) value2) + 0x10;
    }
    while (aux_ptr != GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fb7e0_2, frame.slot_dc));
  }
  if (object6 != 0)
  {
    object6->u32_4 = frame.slot_ac;
    object6->u32_0 = frame.slot_b0;
    object6->u32_8 = frame.slot_a8;
  }
  return;
}
