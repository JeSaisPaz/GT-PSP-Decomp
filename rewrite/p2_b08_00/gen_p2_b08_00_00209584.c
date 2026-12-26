/* GT PSP EBOOT 0x00209584 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00209584(float fvalue, float fvalue2, u32 value3)
{
  Frame_00209584 frame;
  FUN_001fc4f8(fvalue, fvalue2, value3);
  FUN_420f_fix46d76a_00209048(value3, &frame.slot_30, &frame.slot_2c, &frame.slot_28, &frame.slot_24);
  frame.slot_30 = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(GenMulF(fvalue, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_30))), 0.5f)));
  frame.slot_2c = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(GenMulF(fvalue, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_2c))), 0.5f)));
  frame.slot_28 = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(GenMulF(fvalue2, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_28))), 0.5f)));
  frame.slot_24 = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(GenMulF(fvalue2, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_24))), 0.5f)));
  FUN_0020951c(value3, gt_fpu_bits(frame.slot_30), gt_fpu_bits(frame.slot_2c), gt_fpu_bits(frame.slot_28), gt_fpu_bits(frame.slot_24));
  return;
}
