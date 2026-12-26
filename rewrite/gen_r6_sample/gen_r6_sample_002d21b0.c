/* GT PSP EBOOT 0x002d21b0 - leaf helper */
#include "gen_r6_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_002d21b0(float fvalue, GenObj_r6_sample_arg1_bbf214 *value2)
{
  s8 word;
  gen_callee_002b772c(value2->f_c * fvalue, GT_LOAD_P(s32, value2->f_24));
  if (value2->f_34 == 0)
  {
    gen_callee_002b757c(GT_LOAD_P(s32, value2->f_24), 0);
    gen_callee_002b76a4(GT_LOAD_P(s32, value2->f_24), (s32) value2->f_10);
    gen_callee_002b7700(value2->f_14, GT_LOAD_P(s32, value2->f_24));
    word = value2->f_1c;
  }
  else
  {
    gen_callee_002b757c(GT_LOAD_P(s32, value2->f_24), 1);
    gen_callee_002b76a4(GT_LOAD_P(s32, value2->f_24), value2->f_34_u16);
    gen_callee2_002b7700(value2->f_14 * value2->f_10, GT_LOAD_P(s32, value2->f_24));
    word = value2->f_1c;
  }
  gen_callee_002b76d4(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, value2->f_18))), ((float) ((s32) word)) * 0.007874016f, GT_LOAD_P(s32, value2->f_24));
  if (((u8) value2->f_1d) == '\0')
  {
    value2->f_1d_u8 = 1;
    gen_callee_002b764c(GT_LOAD_P(s32, value2->f_24));
    return;
  }
  return;
}
