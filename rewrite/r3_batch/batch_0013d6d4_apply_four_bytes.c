/* GT PSP EBOOT 0x0013D6D4 - store four byte-derived floats to four outputs. */
#include "r3_batch.h"

void batch_0013d6d4_apply_four_bytes(float *out0, float *out1, float *out2, float *out3, u32 b0, u32 b1, u32 b2, u32 b3)
{
  float t0 = gt_fpu_cvt_s_w((s32) (b0 & 0xFFu));
  float t1 = gt_fpu_cvt_s_w((s32) (b1 & 0xFFu));
  float t2 = gt_fpu_cvt_s_w((s32) (b2 & 0xFFu));
  float t3 = gt_fpu_cvt_s_w((s32) (b3 & 0xFFu));
  *out0 = gt_fpu_mul(t0, 0.01f);
  *out1 = gt_fpu_mul(gt_fpu_mul(t1, 5.0f), 9.8f);
  *out2 = gt_fpu_mul(t2, 0.01f);
  *out3 = gt_fpu_mul(gt_fpu_mul(t3, 5.0f), 9.8f);
}


