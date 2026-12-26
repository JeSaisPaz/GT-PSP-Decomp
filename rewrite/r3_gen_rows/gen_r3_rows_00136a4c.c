/* GT PSP EBOOT 0x00136a4c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00136a4c(GenObj_r3_rows_arg0_b0c30d *object)
{
  float fvalue;
  float fvalue2;
  fvalue = gt_fpu_div(gt_fpu_div((float) object->f_11, 10.0f), 100.0f);
  gen_data_004ee990 = gt_fpu_mul(gt_fpu_mul(fvalue, gt_fpu_div((float) object->f_10, 10.0f)), fvalue);
  gen_data_004ee994 = gt_fpu_mul((float) object->f_12, 2.777778f);
  gen_data_004ee998 = gt_fpu_mul((float) object->f_13, 2.777778f);
  gen_data_004ee99c = (float) (((u32) object->f_14) * 100);
  gen_data_004ee9a0 = (float) (((u32) object->f_15) * 100);
  gen_data_004ee9a4 = gt_fpu_div((float) object->f_16, 10.0f);
  gen_data_004ee9a8 = gt_fpu_div((float) object->f_17, 100.0f);
  fvalue2 = gt_fpu_div(gt_fpu_div((float) object->f_19, 10.0f), 100.0f);
  gen_data_004ee9ac = gt_fpu_mul(gt_fpu_mul(fvalue2, gt_fpu_div((float) object->f_10, 10.0f)), fvalue2);
  gen_data_004ee9b0 = gt_fpu_mul((float) object->f_1a, 2.777778f);
  gen_data_004ee9b4 = gt_fpu_mul((float) object->f_1b, 2.777778f);
  gen_data_004ee9b8 = gt_fpu_div((float) object->f_1c, 100.0f);
  gen_data_004ee9bc = gt_fpu_div((float) object->f_1d, 100.0f);
  gen_data_004ee9c0 = gt_fpu_div((float) object->f_1e, 10.0f);
  gen_data_004ee9c4 = gt_fpu_div((float) object->f_8, 100.0f);
  gen_data_004ee9c8 = gt_fpu_div((float) object->f_9, 100.0f);
  gen_data_004ee9cc = gt_fpu_div((float) object->f_a, 100.0f);
  gen_data_004ee9d0 = gt_fpu_mul((float) object->f_b, 2.777778f);
  gen_data_004ee9d4 = gt_fpu_mul((float) object->f_c, 2.777778f);
  gen_data_004ee9d8 = gt_fpu_div((float) object->f_d, 100.0f);
  gen_data_004ee9dc = gt_fpu_div((float) object->f_e, 100.0f);
  gen_data_004ee9e0 = gt_fpu_div((float) object->f_f, 10.0f);
  gen_data_004ee9e4 = gt_fpu_div((float) object->f_0, 100.0f);
  gen_data_004ee9e8 = gt_fpu_div((float) object->f_1, 100.0f);
  gen_data_004ee9ec = gt_fpu_mul((float) object->f_2, 9.8f);
  gen_data_004ee9f4 = gt_fpu_div((float) object->f_4, 10.0f);
  gen_data_004ee9f0 = gt_fpu_div(gt_fpu_sub(gt_fpu_div((float) object->f_3, 10.0f), gt_fpu_div((float) object->f_4, 10.0f)), 1047.1976f);
  gen_data_004ee9f8 = gt_fpu_div((float) object->f_30, 100.0f);
  gen_data_004ee9fc = gt_fpu_div((float) object->f_31, 100.0f);
  gen_data_004eea00 = gt_fpu_div((float) object->f_32, 100.0f);
  gen_data_004eea04 = gt_fpu_div((float) object->f_33, 10.0f);
  gen_data_004eea08 = gt_fpu_div((float) object->f_3a, 100.0f);
  gen_data_004eea0c = gt_fpu_div((float) object->f_3c, 100.0f);
  gen_data_004eea10 = gt_fpu_div((float) object->f_3d, 100.0f);
  return;
}

