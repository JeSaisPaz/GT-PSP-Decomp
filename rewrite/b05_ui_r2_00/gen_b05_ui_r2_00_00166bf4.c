/* GT PSP EBOOT 0x00166bf4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00166bf4(float fvalue, float fvalue2, void *value3)
{
  Frame_00166bf4 frame;
  FUN_7a62_00166178(value3, 0);
  FUN_4c11_0016635c(value3, &frame.slot_50, &frame.slot_4c, &frame.slot_48, &frame.slot_44);
  frame.slot_50 = GenMulF(frame.slot_50, fvalue);
  frame.slot_4c = GenMulF(frame.slot_4c, fvalue2);
  frame.slot_48 = GenMulF(fvalue, frame.slot_48);
  frame.slot_44 = GenMulF(fvalue2, frame.slot_44);
  frame.slot_30 = frame.slot_44;
  frame.slot_2c = frame.slot_48;
  frame.slot_28 = frame.slot_4c;
  frame.slot_24 = frame.slot_50;
  FUN_001669c4(value3, &frame.slot_24, &frame.slot_28, &frame.slot_2c, &frame.slot_30);
  FUN_001664e0(value3);
  FUN_fix27afc8_00162b20(value3, &frame.slot_40, &frame.slot_3c, &frame.slot_38, &frame.slot_34);
  frame.slot_40 = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(GenMulF(fvalue, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_40))), 0.5f)));
  frame.slot_3c = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(GenMulF(fvalue, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c))), 0.5f)));
  frame.slot_38 = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(GenMulF(fvalue2, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_38))), 0.5f)));
  frame.slot_34 = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(GenMulF(fvalue2, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34))), 0.5f)));
  FUN_001628d8(value3, gt_fpu_bits(frame.slot_40), gt_fpu_bits(frame.slot_3c), gt_fpu_bits(frame.slot_38), gt_fpu_bits(frame.slot_34));
  return;
}
