/* GT PSP EBOOT 0x0013D784 - compute the two curve parameters and their derived roots. */
#include "r3_rows.h"

void leaf_0013d784_curve_pair(float *out0, float *out1, float *out2,
                              float c, float a, float d, float b)
{
  float determinant;
  float numerator;
  float twice;
  float p;
  float q;
  float p2;
  float h_q;
  float first_out;
  float h_second;
  out2[0] = 0.0f;
  out1[0] = 0.0f;
  out0[0] = 0.0f;
  if ((((a == 0.0f) || (b == 0.0f)) || (c == 0.0f)) || (d == 0.0f))
    return;
  if (d <= c)
    return;
  if (b <= a)
    return;
  determinant = gt_fpu_sub(gt_fpu_mul(a, d), gt_fpu_mul(b, c));
  if (determinant <= 0.0f)
    return;
  numerator = gt_fpu_sub(gt_fpu_mul(d, gt_fpu_mul(a, a)), gt_fpu_mul(c, gt_fpu_mul(b, b)));
  if (0.0f < numerator)
    return;
  twice = gt_fpu_add(determinant, determinant);
  p = gt_fpu_div(numerator, twice);
  q = gt_fpu_div(gt_fpu_mul(gt_fpu_mul(a, b), gt_fpu_sub(b, a)), determinant);
  p2 = gt_fpu_mul(p, p);
  h_q = r3_fn_00345d7c(q);
  out2[0] = h_q;
  first_out = gt_fpu_div(r3b_neg(p2), q);
  out0[0] = first_out;
  h_second = r3_fn_00345d7c(r3b_neg(first_out));
  out1[0] = gt_fpu_mul(r3b_neg(h_q), h_second);
}

