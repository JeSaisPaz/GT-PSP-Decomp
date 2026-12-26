/* GT PSP EBOOT 0x0010a7dc - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010a7dc(float fvalue, float value2, float fvalue3, float value4, float fvalue5, float value6, float fvalue7, float value8)
{
  Frame_0010a7dc frame;
  float *aux_ptr;
  s32 offset;
  float value_f;
  s32 state;
  float scale_f;
  aux_ptr = &frame.slot_50;
  fvalue3 = GenSubF(fvalue3, fvalue);
  fvalue7 = GenSubF(fvalue7, fvalue5);
  frame.slot_50 = GenMulF(GenAbsF(fvalue7), 0.015625f);
  frame.slot_4c[0] = GenMulF(GenAbsF(fvalue3), 0.015625f);
  if (frame.slot_50 <= GenMulF(GenAbsF(fvalue3), 0.015625f))
  {
    aux_ptr = frame.slot_4c;
  }
  value_f = (float) fn_str_hbinaryreader_003621e8(*aux_ptr);
  state = gt_fpu_trunc_w(value_f);
  fvalue7 = GenDivF(fvalue7, gt_fpu_cvt_s_w(state));
  if (0 < state)
  {
    offset = 0;
    do
    {
      scale_f = GenAddF(fvalue, GenDivF(fvalue3, gt_fpu_cvt_s_w(state)));
      offset = offset + 1;
      value_f = GenAddF(fvalue5, fvalue7);
      FUN_00351218(fvalue, value2, scale_f, value4, fvalue5, value6, GenAddF(fvalue5, fvalue7), value8);
      fvalue5 = value_f;
      fvalue = scale_f;
    }
    while (state != offset);
  }
  return;
}
