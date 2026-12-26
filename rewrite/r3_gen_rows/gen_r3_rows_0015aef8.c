/* GT PSP EBOOT 0x0015aef8 - leaf helper */
#include "r3_gen_rows.h"

u32 gen_r3_rows_0015aef8(GenObj_r3_rows_arg0_d7533e *value, GenObj_r3_rows_arg1_aa848a *value2, s32 value3, s32 value4)
{
  s16 word;
  float fvalue;
  s16 word2;
  fvalue = 0.017453292f;
  value->f_4 = gt_fpu_mul(gt_fpu_mul((float) value2->f_1, 0.01f), 0.017453292f);
  value->f_8 = gt_fpu_mul((float) value2->f_2, 100.0f);
  value->f_c = (float) value2->f_3;
  word = value2->f_4;
  value->f_1c = 0;
  value->f_14 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) word), 1000.0f);
  word2 = value2->f_6;
  value->f_20 = gt_fpu_cvt_s_w(value4);
  value->f_18 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) word2), 1000.0f);
  gen_callee_00142734(((void *) value) + 0x24, 2, &value->f_14, &value->f_1c, 0, 0);
  value->f_30 = 0;
  value->f_34 = gt_fpu_cvt_s_w(value4 + value3);
  value->f_10 = gt_fpu_div(1.0f, gt_fpu_cvt_s_w(value4));
  value->f_38 = gt_fpu_div((float) value2->f_8, 100.0f);
  value->f_3c = gt_fpu_div((float) value2->f_9, 100.0f);
  gen_callee_00142734(((void *) value) + 0x40, 2, &value->f_30, &value->f_38, 0, 0);
  value->f_4c = gt_fpu_div(gt_fpu_mul((float) value2->f_a, fvalue), 100.0f);
  value->f_50 = gt_fpu_div(gt_fpu_mul((float) value2->f_b, fvalue), 100.0f);
  return gen_callee_00142734((void *) (((u8 *) value) + 0x54), 2, &value->f_30, &value->f_4c, 0, 0);
}


