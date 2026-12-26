/* GT PSP EBOOT 0x0044f55c - leaf helper */
#include "r8u_t23.h"

u32 r8u_t23_0044f55c(GenObj_t23_arg0_b293d0 *object, float *value2, GenObj_t23_arg2_0e669a *object3)
{
  GenFrame_0044f55c frame;
  float *out = value2;
  float *cursor;
  s32 offset;
  float *cursor2;
  float *cursor3;
  s32 offset2;
  s32 index;
  float *cursor4;
  float *cursor5;
  s32 state;
  s32 offset3;
  s32 offset4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  cursor3 = frame.f_70;
  offset4 = 4;
  cursor5 = frame.f_70 + 2;
  fvalue3 = 0.0f;
  frame.f_70[2] = object->f_0;
  frame.f_70[4] = object->f_8;
  frame.f_70[3] = object->f_4;
  frame.f_70[5] = object->f_c;
  frame.f_70[0] = object3->f_0;
  frame.f_70[1] = object3->f_4;
  index = 0;
  cursor4 = cursor5;
  while (1)
  {
    offset3 = index + 1;
    frame.f_50 = index * 8;
    fvalue = __builtin_fabsf(*cursor4);
    if (offset3 < 2)
    {
      cursor = frame.f_70 + offset3;
      cursor2 = (frame.f_70 + index) + 5;
      offset = offset3;
      offset2 = offset4;
      do
      {
        fvalue2 = __builtin_fabsf(frame.f_70[(2 + (index * 2)) + (offset2 >> 2)]);
        offset = offset + 1;
        offset2 = offset2 + 4;
        if (fvalue < fvalue2)
        {
          fvalue = cursor5[index];
          cursor5[index] = cursor2[-2];
          cursor2[-2] = fvalue;
          fvalue = cursor5[index + 2];
          cursor5[index + 2] = *cursor2;
          *cursor2 = fvalue;
          fvalue = *cursor3;
          *cursor3 = *cursor;
          *cursor = fvalue;
          fvalue = fvalue2;
        }
        cursor2 = cursor2 + 1;
        cursor = cursor + 1;
      }
      while (offset != 2);
    }
    if (fvalue == fvalue3)
      break;
    offset = offset3;
    offset2 = offset4;
    if (offset3 < 2)
    {
      do
      {
        fvalue = gt_fpu_div(gt_fpu_neg(frame.f_70[(2 + (index * 2)) + (offset2 >> 2)]), *cursor4);
        gen_callee_003491bc(fvalue, cursor5, offset, index);
        state = offset + 1;
        frame.f_70[offset] = gt_fpu_add(frame.f_70[offset], gt_fpu_mul(fvalue, frame.f_70[index]));
        offset = state;
        offset2 = offset2 + 4;
      }
      while (state != 2);
    }
    cursor4 = cursor4 + 3;
    cursor3 = cursor3 + 1;
    offset4 = offset4 + 4;
    index = offset3;
    if (offset3 == 2)
    {
      cursor4 = frame.f_70 + 3;
      cursor5 = frame.f_70 + 7;
      index = 1;
      offset4 = 2;
      do
      {
        fvalue3 = frame.f_70[index];
        cursor3 = out + index;
        *cursor3 = fvalue3;
        if (offset4 < 2)
        {
          cursor = out + offset4;
          cursor2 = cursor5;
          offset3 = offset4;
          do
          {
            fvalue2 = *cursor;
            fvalue = *cursor2;
            offset3 = offset3 + 1;
            cursor = cursor + 1;
            cursor2 = cursor2 + 2;
            fvalue3 = gt_fpu_sub(fvalue3, gt_fpu_mul(fvalue2, fvalue));
            *cursor3 = fvalue3;
          }
          while (offset3 != 2);
        }
        cursor2 = cursor4 + (index * 2);
        index = index + (-1);
        offset4 = offset4 + (-1);
        cursor4 = cursor4 + (-1);
        cursor5 = cursor5 + (-3);
        *cursor3 = gt_fpu_div(fvalue3, *cursor2);
      }
      while (index != (-1));
      return 1;
    }
  }

  return 0;
}

