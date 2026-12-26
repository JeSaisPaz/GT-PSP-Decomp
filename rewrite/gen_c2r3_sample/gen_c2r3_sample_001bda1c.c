/* GT PSP EBOOT 0x001bda1c - leaf helper */
#include "gen_c2r3_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001bda1c(float value_float, GenObj_c2r3_sample_arg1_7471e2 *value2, GenObj_c2r3_sample_arg2_b293d0 *object3)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_001bda1c frame;
  u32 word;
  u32 word2;
  u32 word3;
  value2->f_cc = 0;
  if (((void *) ((void *) (&value2->f_b0))) != object3)
  {
    word3 = object3->f_0;
    word2 = object3->f_4;
    word = object3->f_8;
    value2->f_bc = object3->f_c;
    value2->f_b4 = word2;
    value2->f_b8 = word;
    value2->f_b0 = word3;
  }
  value2->f_c0 = value;
  if (((void *) (&value2->f_d0)) != frame.f_10)
  {
    value2->f_dc = 0xbf800000;
    value2->f_d0 = 0;
    value2->f_d4 = 0;
    value2->f_d8 = 0xbf800000;
  }
  return;
}
