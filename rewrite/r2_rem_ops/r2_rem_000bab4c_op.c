/* GT PSP EBOOT 0x000bab4c - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

float r2_rem_000bab4c_op(float fvalue, GenObj_rem_arg1_15919b *value2)
{
  GenFrame_000bab4c frame = {0};
  s32 state;
  GenObj_rem_000bab4c_tmp2 *entry;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  entry = GT_LOAD_P(GenObj_rem_000bab4c_tmp2, value2->f_14);
  state = gen_callee_000ba9c4(value2, frame.f_30);
  if (state == 0)
  {
    fvalue2 = gen_callee2_001428c0(fvalue, ((void *) entry) + 0xe4);
    fvalue3 = gen_callee2_001428c0(fvalue, ((void *) entry) + 0xf0);
    fvalue4 = (float) gen_callee2_000b75c4(fvalue2, fvalue3, value2->f_24);
    fvalue = fvalue + fvalue4;
  }
  else
  {
    fvalue4 = (float) gen_callee_000b75ec(gt_fpu_from_bits(frame.f_30[0]), value2->f_24);
    if (fvalue4 < (-1.0f))
    {
      fvalue4 = -1.0f;
    }
    else
      if (1.0f < fvalue4)
    {
      fvalue4 = 1.0f;
    }
    fvalue = (fvalue4 * entry->f_28c) + fvalue;
    if (fvalue < 0.1f)
    {
      fvalue = 0.1f;
    }
  }
  return fvalue;
}
