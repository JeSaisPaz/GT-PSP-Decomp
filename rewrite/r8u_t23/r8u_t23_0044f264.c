/* GT PSP EBOOT 0x0044f264 - leaf helper */
#include "r8u_t23.h"
#include "../include/gt_fpu.h"

u32 r8u_t23_0044f264(GenObj_t23_arg0_ee5678 *object, float *value2, GenObj_t23_arg2_c76783 *object3)
{
  GenFrame_0044f264 frame __attribute__((aligned(16)));
  float *out = value2;
  float *cursor;
  float *cursor2;
  s32 offset;
  float *cursor3;
  s32 offset2;
  s32 index;
  float *cursor4;
  float *cursor5;
  s32 offset3;
  s32 offset4;
  s32 offset5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float buffer[2] = {0}; /* original reads unwritten stack buffer slots here; 0 matches the allowed deterministic choice. */
  cursor5 = frame.f_90;
  offset3 = 4;
  offset5 = 0;
  cursor3 = frame.f_90 + 3;
  fvalue3 = 0.0f;
  frame.f_90[3] = object->f_0;
  frame.f_90[6] = object->f_c;
  frame.f_6c[0] = object->f_18;
  frame.f_90[4] = object->f_4;
  frame.f_90[7] = object->f_10;
  frame.f_6c[1] = object->f_1c;
  frame.f_90[5] = object->f_8;
  frame.f_90[8] = object->f_14;
  frame.f_6c[2] = object->f_20;
  frame.f_90[0] = object3->f_0;
  frame.f_90[1] = object3->f_4;
  frame.f_90[2] = object3->f_8;
  index = 0;
  cursor4 = cursor3;
  do
  {
    offset4 = index + 1;
    fvalue2 = gt_fpu_abs(*cursor4);
    if (offset4 < 3)
    {
      cursor = (frame.f_90 + index) + 10;
      cursor2 = frame.f_90 + offset4;
      offset = offset4;
      offset2 = offset3;
      do
      {
        fvalue = gt_fpu_abs(frame.f_90[3 + index * 3 + (offset2 >> 2)]);
        offset = offset + 1;
        offset2 = offset2 + 4;
        if (fvalue2 < fvalue)
        {
          fvalue2 = cursor3[index];
          cursor3[index] = cursor[-6];
          cursor[-6] = fvalue2;
          fvalue2 = cursor3[index + 3];
          cursor3[index + 3] = cursor[-3];
          cursor[-3] = fvalue2;
          fvalue2 = cursor3[index + 6];
          cursor3[index + 6] = *cursor;
          *cursor = fvalue2;
          fvalue2 = *cursor5;
          *cursor5 = *cursor2;
          *cursor2 = fvalue2;
          fvalue2 = fvalue;
        }
        cursor = cursor + 1;
        cursor2 = cursor2 + 1;
      }
      while (offset != 3);
    }
    if (fvalue2 == fvalue3)
    {
      return 0;
    }
    frame.f_50 = offset3;
    if (offset4 < 3)
    {
      offset = offset4;
      do
      {
        fvalue2 = gt_fpu_div(gt_fpu_neg(frame.f_90[3 + index * 3 + (offset3 >> 2)]), *cursor4);
        offset3 = offset3 + 4;
        gen_callee_00349650(fvalue2, cursor3, offset, index);
        cursor2 = frame.f_90 + offset;
        offset = offset + 1;
        *cursor2 = gt_fpu_add(*cursor2, gt_fpu_mul(fvalue2, frame.f_90[index]));
      }
      while (offset != 3);
    }
    cursor4 = cursor4 + 4;
    cursor5 = cursor5 + 1;
    offset3 = frame.f_50 + 4;
    offset5 = offset5 + 0xc;
    index = offset4;
  }
  while (offset4 != 3);
  cursor4 = frame.f_90 + 5;
  cursor5 = buffer;
  offset3 = 2;
  index = 3;
  offset5 = 0x18;
  do
  {
    fvalue3 = frame.f_90[offset3];
    cursor3 = out + offset3;
    *cursor3 = fvalue3;
    if (index < 3)
    {
      cursor = out + index;
      cursor2 = cursor5;
      offset4 = index;
      do
      {
        fvalue = *cursor;
        fvalue2 = *cursor2;
        offset4 = offset4 + 1;
        cursor = cursor + 1;
        cursor2 = cursor2 + 3;
        fvalue3 = gt_fpu_sub(fvalue3, gt_fpu_mul(fvalue, fvalue2));
        *cursor3 = fvalue3;
      }
      while (offset4 != 3);
    }
    cursor2 = cursor4 + (offset5 / 4);
    offset3 = offset3 + (-1);
    index = index + (-1);
    cursor4 = cursor4 + (-1);
    offset5 = offset5 + (-0xc);
    cursor5 = cursor5 + (-4);
    *cursor3 = gt_fpu_div(fvalue3, *cursor2);
  }
  while (offset3 != (-1));
  return 1;
}
