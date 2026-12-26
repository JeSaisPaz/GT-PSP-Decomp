/* GT PSP EBOOT 0x002e46f8 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002e46f8(float fvalue, Arg1Object_8b8af5 *value2)
{
  LocalView_p2_b11_00_002e46f8_tmp *object_ptr;
  void *aux_ptr;
  float value_f;
  object_ptr = 0;
  if ((-1) < GT_LOAD_P(LocalView_p2_b11_00_002e46f8_tmp, value2->ptr_4)->s32_8)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b11_00_002e46f8_tmp, value2->ptr_4);
  }
  while (object_ptr != 0)
  {
    value_f = GenAddF(object_ptr->f32_1c, fvalue);
    aux_ptr = 0;
    if ((-1) < GT_LOAD_P(LocalView_p2_b11_00_NestedView_002e46f8_1, object_ptr->ptr_4)->s32_8)
    {
      aux_ptr = GT_LOAD_P(LocalView_p2_b11_00_NestedView_002e46f8_1, object_ptr->ptr_4);
    }
    object_ptr->f32_1c = value_f;
    if (object_ptr->f32_20 < value_f)
    {
      FUN_002e2dcc(object_ptr);
      object_ptr = aux_ptr;
    }
    else
    {
      FUN_f2ce_002e2920(GT_LOAD_P(u16, object_ptr->ptr_10), (s32) object_ptr->s16_14, gt_fpu_trunc_w(GenAddF(gt_fpu_cvt_s_w((s32) object_ptr->s16_18), GenMulF(GenMulF(GenSubF(gt_fpu_cvt_s_w((s32) object_ptr->s16_16), gt_fpu_cvt_s_w((s32) object_ptr->s16_18)), value_f), object_ptr->f32_24))));
      object_ptr = aux_ptr;
    }
  }

  return;
}
