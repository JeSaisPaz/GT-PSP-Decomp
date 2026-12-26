/* GT PSP EBOOT 0x0006e054 - leaf helper */
#include "gen_front_06.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006e054(float fvalue, GenObj_front_06_arg1_ce7d5f *value2)
{
  u32 word;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue3 = value2->f_40;
  if (value2->f_38 <= fvalue3)
  {
    value2->f_3c = gt_fpu_from_bits(value2->f_34_u32);
    value2->f_44 = (value2->f_44 & 0xfffffffc) | ((value2->f_44 & 1) << 1);
  }
  else
  {
    word = value2->f_44;
    fvalue2 = GenDivF(fvalue3, value2->f_38);
    if (((s32) (word << 0x1d)) < 0)
    {
      fvalue2 = (float) gen_callee_08e445_00362524(GenMulF(GenSubF(fvalue2, 0.5f), 3.1415927f));
      fvalue2 = GenMulF(GenAddF(fvalue2, 1.0f), 0.5f);
    }
    fvalue4 = value2->f_2c;
    fvalue2 = (float) gen_callee_6a7862_00363720(fvalue2, gt_fpu_from_bits(value2->f_28));
    value2->f_44 = word | 2;
    value2->f_3c = GenAddF(fvalue4, GenMulF(fvalue2, GenSubF(value2->f_34, fvalue4)));
    if ((word & 1) == 0)
    {
      value2->f_40 = GenAddF(fvalue, fvalue3);
    }
    else
    {
      value2->f_44 = (word & 0xfffffffe) | 2;
    }
  }
  return;
}
