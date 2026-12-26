/* GT PSP EBOOT 0x001dcf48 - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001dcf48(u32 value, float *object2, float *object3)
{
  Frame_001dcf48 frame;
  FUN_001dc570(frame.slot_20, value);
  if (GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001dcf48_1, frame.slot_20[0]) == 0)
  {
    FUN_02e9_0016635c(value, 0, 0, object2, object3);
  }
  else
  {
    if (object2 != 0)
    {
      *object2 = gt_fpu_cvt_s_w((s32) GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001dcf48_1, frame.slot_20[0])->s16_12);
    }
    if (object3 != 0)
    {
      *object3 = gt_fpu_cvt_s_w((s32) GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001dcf48_1, frame.slot_20[0])->s16_14);
    }
  }
  return FUN_002579ec(frame.slot_20);
}
