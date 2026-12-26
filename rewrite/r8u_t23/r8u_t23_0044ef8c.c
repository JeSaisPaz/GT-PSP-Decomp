/* GT PSP EBOOT 0x0044ef8c - leaf helper */
#include "r8u_t23.h"

u32 r8u_t23_0044ef8c(void *value, float *value2, GenObj_t23_arg2_dcc0bc *object3)
{
  GenFrame_0044ef8c frame;
  float *out = value2;
  float *cursor;
  s32 offset;
  float *cursor2;
  float *handle;
  float *cursor3;
  s32 offset2;
  s32 offset3;
  float *cursor4;
  float *cursor5;
  float *handle2;
  float *handle3;
  s32 offset4;
  s32 offset5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  cursor5 = frame.f_b0;
  fvalue3 = 0.0f;
  gen_callee_0034a734(frame.f_a0, value);
  offset4 = 4;
  frame.f_b0[0] = object3->f_0;
  frame.f_b0[1] = object3->f_4;
  frame.f_b0[2] = object3->f_8;
  frame.f_b0[3] = object3->f_c;
  offset3 = 0;
  cursor4 = frame.f_a0;
  do
  {
    offset5 = offset3 + 1;
    fvalue2 = __builtin_fabsf(*cursor4);
    if (offset5 < 4)
    {
      handle3 = (frame.f_a0 + offset3) + 4;
      cursor = (frame.f_a0 + offset3) + 0xc;
      handle2 = (frame.f_a0 + offset3) + 8;
      cursor2 = frame.f_70 + offset5;
      cursor3 = frame.f_b0 + offset5;
      offset = offset5;
      offset2 = offset4;
      do
      {
        fvalue = __builtin_fabsf(frame.f_a0[(offset3 * 4) + (offset2 >> 2)]);
        handle = frame.f_a0 + offset3;
        offset = offset + 1;
        offset2 = offset2 + 4;
        if (fvalue2 < fvalue)
        {
          fvalue2 = *handle;
          *handle = cursor2[-0xc];
          cursor2[-0xc] = fvalue2;
          fvalue2 = *handle3;
          *handle3 = cursor2[-8];
          cursor2[-8] = fvalue2;
          fvalue2 = *handle2;
          *handle2 = cursor2[-4];
          cursor2[-4] = fvalue2;
          fvalue2 = *cursor;
          *cursor = *cursor2;
          *cursor2 = fvalue2;
          fvalue2 = *cursor5;
          *cursor5 = *cursor3;
          *cursor3 = fvalue2;
          fvalue2 = fvalue;
        }
        cursor2 = cursor2 + 1;
        cursor3 = cursor3 + 1;
      }
      while (offset != 4);
    }
    if (fvalue2 == fvalue3)
    {
      return 0;
    }
    frame.f_50 = offset4;
    if (offset5 < 4)
    {
      offset = offset5;
      do
      {
        fvalue2 = gt_fpu_div(gt_fpu_neg(frame.f_a0[(offset3 * 4) + (offset4 >> 2)]), *cursor4);
        offset4 = offset4 + 4;
        gen_callee_0034a24c(fvalue2, frame.f_a0, offset, offset3);
        cursor3 = frame.f_b0 + offset;
        offset = offset + 1;
        *cursor3 = gt_fpu_add(*cursor3, gt_fpu_mul(fvalue2, frame.f_b0[offset3]));
      }
      while (offset != 4);
    }
    cursor4 = cursor4 + 5;
    cursor5 = cursor5 + 1;
    offset4 = frame.f_50 + 4;
    offset3 = offset5;
  }
  while (offset5 != 4);
  cursor4 = frame.f_a0 + 3;
  cursor5 = &frame.f_54;
  offset3 = 3;
  offset4 = 4;
  do
  {
    fvalue3 = frame.f_b0[offset3];
    cursor3 = out + offset3;
    *cursor3 = fvalue3;
    if (offset4 < 4)
    {
      cursor = out + offset4;
      cursor2 = cursor5;
      offset5 = offset4;
      do
      {
        fvalue = *cursor;
        fvalue2 = *cursor2;
        offset5 = offset5 + 1;
        cursor = cursor + 1;
        cursor2 = cursor2 + 4;
        fvalue3 = gt_fpu_sub(fvalue3, gt_fpu_mul(fvalue, fvalue2));
        *cursor3 = fvalue3;
      }
      while (offset5 != 4);
    }
    cursor2 = cursor4 + (offset3 * 4);
    offset3 = offset3 + (-1);
    offset4 = offset4 + (-1);
    cursor4 = cursor4 + (-1);
    cursor5 = cursor5 + (-5);
    *cursor3 = gt_fpu_div(fvalue3, *cursor2);
  }
  while (offset3 != (-1));
  return 1;
}

