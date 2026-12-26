/* GT PSP EBOOT 0x000fc10c - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000fc10c_op(float value, float value_b, float value_c, float value_d)
{
  return gt_fpu_add(gt_fpu_mul(gt_fpu_mul(gt_fpu_sub(1.0f, value_b), gt_fpu_sub(1.0f, gt_fpu_mul(gt_fpu_sub(1.0f, value), gt_fpu_sub(1.0f, value_d)))), value_c), gt_fpu_sub(1.0f, gt_fpu_sub(1.0f, value_b)));
}

