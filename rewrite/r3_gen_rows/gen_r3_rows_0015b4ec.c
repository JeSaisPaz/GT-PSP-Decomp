/* GT PSP EBOOT 0x0015b4ec - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0015b4ec(GenObj_r3_rows_arg0_aeae22 *value, GenObj_r3_rows_arg1_024d8d *value2)
{
  GenFrame_0015b4ec frame;
  s32 state;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  float fvalue13;
  fvalue6 = GT_LOAD_P(GenObj_r3_rows_GenObjNest_0015b4ec_1, value2->f_c)->f_8;
  fvalue = GT_LOAD_P(GenObj_r3_rows_GenObjNest_0015b4ec_1, value->f_c)->f_8;
  gen_callee_0015b174(value, &frame.f_60);
  state = gen_callee_0015b158(value2);
  fvalue3 = (float) gen_callee_0015b194(value2, 0, &frame.f_6c, &frame.f_70);
  if (0 < state)
  {
    offset = 0;
    do
    {
      fvalue7 = frame.f_68;
      fvalue2 = frame.f_70;
      offset = offset + 1;
      fvalue9 = frame.f_6c;
      fvalue8 = frame.f_64;
      fvalue4 = (float) gen_callee_0015b194(value2, offset, &frame.f_6c, &frame.f_70);
      fvalue11 = gt_fpu_sub(frame.f_68, fvalue7);
      fvalue12 = gt_fpu_sub(frame.f_6c, fvalue9);
      fvalue10 = gt_fpu_sub(frame.f_64, fvalue8);
      fvalue5 = (float) gen_callee_00345d7c(gt_fpu_add(gt_fpu_add(gt_fpu_mul(fvalue12, fvalue12), gt_fpu_mul(fvalue11, fvalue11)), gt_fpu_mul(fvalue10, fvalue10)));
      if (offset != 1)
      {
        fvalue2 = frame.f_70;
      }
      if (11.111112f <= gt_fpu_div(fvalue5, fvalue2))
      {
        fvalue9 = gt_fpu_sub(frame.f_60, fvalue9);
        fvalue7 = gt_fpu_sub(frame.f_5c, fvalue7);
        fvalue8 = gt_fpu_sub(frame.f_58, fvalue8);
        fvalue2 = gt_fpu_div(gt_fpu_add(gt_fpu_add(gt_fpu_mul(fvalue12, fvalue9), gt_fpu_mul(fvalue11, fvalue7)), gt_fpu_mul(fvalue10, fvalue8)), gt_fpu_mul(fvalue5, fvalue5));
        if (0.0f <= fvalue2)
        {
          fvalue13 = 1.1f;
          if (fvalue2 <= 1.1f)
          {
            fvalue3 = gt_fpu_add(fvalue3, gt_fpu_mul(fvalue2, gt_fpu_sub(fvalue4, fvalue3)));
            if (0.0f < fvalue3)
            {
              fvalue2 = gt_fpu_sub(gt_fpu_mul(fvalue10, fvalue9), gt_fpu_mul(fvalue12, fvalue8));
              fvalue8 = gt_fpu_sub(gt_fpu_mul(fvalue11, fvalue8), gt_fpu_mul(fvalue10, fvalue7));
              fvalue7 = gt_fpu_sub(gt_fpu_mul(fvalue12, fvalue7), gt_fpu_mul(fvalue11, fvalue9));
              fvalue2 = (float) gen_callee_00345d7c(gt_fpu_add(gt_fpu_add(gt_fpu_mul(fvalue8, fvalue8), gt_fpu_mul(fvalue2, fvalue2)), gt_fpu_mul(fvalue7, fvalue7)));
              fvalue3 = gt_fpu_sub(1.0f, fvalue3);
              fvalue13 = gt_fpu_add(gt_fpu_mul(gt_fpu_mul(fvalue3, fvalue3), -0.6f), fvalue13);
              if (1.0f < fvalue13)
              {
                fvalue13 = 1.0f;
              }
              fvalue3 = gt_fpu_mul(gt_fpu_mul(gt_fpu_add(fvalue, fvalue6), 0.5f), fvalue13);
              if (gt_fpu_div(fvalue2, fvalue5) <= fvalue3)
              {
                fvalue3 = gt_fpu_div(gt_fpu_div(fvalue2, fvalue5), fvalue3);
                fvalue3 = gt_fpu_add(gt_fpu_mul(gt_fpu_mul(fvalue3, fvalue3), -1.2f), 1.2f);
                if (1.0f < fvalue3)
                {
                  fvalue3 = 1.0f;
                }
                GT_LOAD_P(GenObj_r3_rows_GenObjNest_0015b4ec_3, value->f_8)->f_67c = gt_fpu_add(gt_fpu_mul(fvalue3, fvalue13), GT_LOAD_P(GenObj_r3_rows_GenObjNest_0015b4ec_3, value->f_8)->f_67c);
                return;
              }
            }
          }
        }
      }
      fvalue3 = fvalue4;
    }
    while (state != offset);
  }
  return;
}

