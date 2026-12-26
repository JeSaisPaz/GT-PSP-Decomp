/* GT PSP EBOOT 0x00178460 - leaf helper */
#include "p2r9g_b05_00.h"
u32 p2r9g_p2r9g_b05_00_00178460(s32 value, s32 value2, u32 value3, s32 value4, s32 value5)
{
  Frame_00178460 frame;
  s8 state;
  LocalView_p2r9g_b05_00_00178460_tmp *object_ptr;
  LocalView_p2r9g_b05_00_00178460_ptr *item_ptr;
  s32 result;
  u32 call_result;
  LocalView_p2r9g_b05_00_00178460_tmp4 *node_ptr;
  s32 status;
  s32 out_value;
  float value_f;
  float scale_f;
  float ratio_f;
  object_ptr = (void *) FUN_001a6c8c(value3);
  if (object_ptr != 0)
  {
    value_f = gt_fpu_cvt_s_w(value4);
    scale_f = gt_fpu_cvt_s_w(value5);
    ratio_f = GenSqrtF(GenAddF(GenMulF(value_f, value_f), GenMulF(scale_f, scale_f)));
    node_ptr = (LocalView_p2r9g_b05_00_00178460_tmp4 *) ((__INTPTR_TYPE__) 8);
    if (0.0f < ratio_f)
    {
      result = 1;
      if ((object_ptr->u32_138 & 0x20) == 0)
      {
        node_ptr = (LocalView_p2r9g_b05_00_00178460_tmp4 *) ((__INTPTR_TYPE__) 4);
        result = 2;
      }
      value_f = (float) FUN_00362fbc(GenDivF(scale_f, ratio_f), GenDivF(value_f, ratio_f));
      out_value = gt_fpu_trunc_w(GenDivF(GenAddF(GenAddF(GenDivF(GenMulF(value_f, 180.0f), 3.1415927f), 180.0f), GenMulF(gt_fpu_cvt_s_w(result), 22.5f)), GenMulF(gt_fpu_cvt_s_w(result), 45.0f)));
      status = 0;
      if (((u32) ((__UINTPTR_TYPE__) node_ptr)) != ((u32) out_value))
      {
        status = out_value * result;
      }
      node_ptr = (LocalView_p2r9g_b05_00_00178460_tmp4 *) ((__INTPTR_TYPE__) (value2 + value));
      if (node_ptr->s8_149 != status)
      {
        node_ptr->u8_148 = 5;
      }
      state = (((s8) gt_fpu_trunc_w(GenDivF(ratio_f, 10.0f))) + node_ptr->s8_148) + '\x01';
      node_ptr->s8_148 = state;
      if ('\t' < state)
      {
        FUN_001a695c(value3, &frame.slot_48, &frame.slot_44);
        call_result = gen_arru32_004da768[status];
        item_ptr = (void *) FUN_00257c20(0x40, 4);
        FUN_001d2378(gt_fpu_from_bits(frame.slot_48), gt_fpu_from_bits(frame.slot_44), item_ptr, value3, object_ptr, call_result, value2, 0);
        GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c5758);
        item_ptr->u8_3c = 0;
        GT_STORE_P(frame.slot_50 , (void *) item_ptr);
        thunk_FUN_32e0_00257ab8(frame.slot_4c, &frame.slot_50);
        FUN_3d38_0017383c(value, frame.slot_4c);
        FUN_002579ec(frame.slot_4c);
        node_ptr->u8_148 = 0;
      }
      node_ptr->s8_149 = (s8) status;
      return (u8) ('\t' < state);
    }
  }
  return (u8) (0);
}
