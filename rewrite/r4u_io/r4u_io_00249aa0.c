/* GT PSP EBOOT 0x00249aa0 - leaf helper */
#include "r4u_io.h"
#include "../include/gt_fpu.h"

float r4u_io_00249aa0(R4uObj_00249aa0_value *value, void *value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  R4uFrame_00249aa0 frame;
  u32 word;
  u32 word2;
  word2 = 0;
  if ((value->f_58 & 0x200) == 0)
  {
    word = value->f_3c;
    value->f_28 = 0;
    frame.f_18 = value3;
    frame.f_14 = value4;
    frame.f_10 = value5;
    frame.f_c = value6;
    frame.f_8 = value7;
    frame.f_4 = value8;
    r4u_callee2_0024979c(value, value2, &frame.f_18, 0, 1);
    word2 = value->f_28;
    value->f_3c = word;
  }
  return gt_fpu_from_bits(word2);
}
