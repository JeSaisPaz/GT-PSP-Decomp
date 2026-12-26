/* GT PSP EBOOT 0x0030a4b8 - leaf helper */
#include "p2_b12_00.h"
float gen_p2_b12_00_0030a4b8(Arg0Object_2ce701 *value)
{
  LocalView_p2_b12_00_0030a4b8_ptr *object_ptr;
  float value_f;
  float scale_f;
  FUN_00330888(((void *) value) + 4);
  scale_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_108));
  for (object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030a4b8_ptr, value->ptr_fc); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030a4b8_ptr, object_ptr->ptr_8))
  {
    value_f = (float) GT_LOAD_FN(Vcall_0030a4b8_1, GT_LOAD_P(Vtable_0030a4b8_obj1, ((LocalView_p2_b12_00_0030a4b8_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_14)(((LocalView_p2_b12_00_0030a4b8_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0)));
    scale_f = GenAddF(scale_f, value_f);
  }

  value_f = 1.0f;
  if (gt_fpu_bits(value->f32_104) != 0)
  {
    value_f = GenDivF(scale_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_104)));
  }
  FUN_73c9_00330b24(((void *) value) + 4);
  return value_f;
}
