/* GT PSP EBOOT 0x00105b60 - leaf helper */
#include "p2r9g_b04_00.h"
LocalView_p2r9g_b04_00_00105b60_tmp4 *p2r9g_p2r9g_b04_00_00105b60(float fvalue, float fvalue2, float fvalue3, Arg3Object_a06ba0 *value4)
{
  s32 row;
  LocalView_p2r9g_b04_00_00105b60_ptr *object_ptr;
  float scale_f;
  u32 offset;
  LocalView_p2r9g_b04_00_00105b60_tmp4 *item_ptr;
  float ratio_f;
  LocalView_p2r9g_b04_00_00105b60_tmp5 *node_ptr;
  float factor_f;
  float weight_f;
  float delta_f;
  s32 state;
  offset = (u32) value4->u16_10;
  item_ptr = (LocalView_p2r9g_b04_00_00105b60_tmp4 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(GenMulF(GenMulF(GenSubF(fvalue, value4->f32_18), (float) offset), value4->f32_28)));
  state = gt_fpu_trunc_w(GenMulF(GenMulF(GenSubF(fvalue3, value4->f32_1c), (float) value4->u16_12), value4->f32_2c));
  if (((s32) ((__UINTPTR_TYPE__) item_ptr)) < 0)
  {
    item_ptr = 0;
  }
  else
    if ((s32) (offset - 1) < ((s32) ((__UINTPTR_TYPE__) item_ptr)))
  {
    item_ptr = (LocalView_p2r9g_b04_00_00105b60_tmp4 *) ((__INTPTR_TYPE__) (offset - 1));
  }
  row = 0;
  if ((-1) < state)
  {
    row = ((s32) value4->u16_12) - 1;
    if (state <= row)
    {
      row = state;
    }
    row = ((s32) offset) * row;
  }
  object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b04_00_00105b60_ptr, value4->ptr_14)) + (u32) (((s32) (gt_u32_from_ptr(item_ptr) + (u32) row)) * 4)))));
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00105b60_tmp5, object_ptr->ptr_0);
  if (item_ptr != 0)
  {
    weight_f = 3.4028235e+38f;
    factor_f = item_ptr->f32_4;
    node_ptr = (void *) item_ptr;
    while (1)
    {
      ratio_f = GenSubF(node_ptr->f32_8, fvalue2);
      delta_f = GenSubF(node_ptr->f32_c, fvalue3);
      factor_f = GenAddF(GenAddF(GenMulF(GenSubF(factor_f, fvalue), GenSubF(factor_f, fvalue)), GenMulF(ratio_f, ratio_f)), GenMulF(delta_f, delta_f));
      object_ptr = ((void *) object_ptr) + 4;
      if (factor_f < weight_f)
      {
        item_ptr = (void *) node_ptr;
        weight_f = factor_f;
      }
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00105b60_tmp5, object_ptr->ptr_0);
      if (node_ptr == 0)
        break;
      factor_f = node_ptr->f32_4;
    }

  }
  return item_ptr;
}
