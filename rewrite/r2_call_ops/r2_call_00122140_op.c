/* GT PSP EBOOT 0x00122140 - call leaf operation */
#include "r2_call_ops.h"
float r2_call_00122140_op(float value)
{
  float amount;
  amount = (float) r2_ext_00362604(gt_fpu_mul(gt_fpu_mul(value, 0.5f), 0.017453292f));
  amount = (float) fn_str_hbinaryreader_00361f0c(gt_fpu_div(1.0f, gt_fpu_mul(gt_fpu_mul(gt_fpu_div(1.0f, amount), 0.410066f), 2.309404f)));
  return gt_fpu_mul(gt_fpu_add(amount, amount), 57.29578f);
}

