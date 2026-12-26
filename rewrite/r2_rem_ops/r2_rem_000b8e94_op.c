/* GT PSP EBOOT 0x000b8e94 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

float r2_rem_000b8e94_op(float fvalue, GenObj_rem_arg1_086dbb *value2)
{
  GenFrame_000b8e94 frame = {0};
  u32 result;
  GenObj_rem_000b8e94_tmp2 *entry;
  u32 state;
  GenObj_rem_000b8e94_tmp4 *entry2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue5 = 1.0f;
  entry2 = GT_LOAD_P(GenObj_rem_000b8e94_tmp4, value2->f_24);
  gen_callee_000c10b8(frame.f_40, gt_ptr_from_u32(value2->f_1c), entry2->f_10);
  state = (u32) entry2->f_11;
  if (frame.f_40[0] == state)
  {
    state = 0;
  }
  result = gen_callee_000c1324(frame.f_40, state);
  entry = gen_callee_000c10c4(frame.f_40, result);
  fvalue4 = entry->f_8 - gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_000b8e94_tmp4, value2->f_8)->f_14);
  fvalue3 = entry->f_4 - *(float *) (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000b8e94_tmp4, value2->f_8) + 0x10);
  fvalue4 = (float) gen_callee_00345d7c((fvalue3 * fvalue3) + (fvalue4 * fvalue4));
  fvalue3 = (((float) ((s32) entry->f_1)) * 0.01f) + fvalue5;
  if (fvalue5 < fvalue3)
  {
    fvalue4 = fvalue4 / (fvalue3 * fvalue3);
  }
  fvalue3 = (float) gen_callee_000c0a30(value2);
  fvalue4 = fvalue4 - (fvalue3 * ((float) (*(u8 *) (void *) &entry2->f_50)));
  if (0.0f < fvalue4)
  {
    entry2 = GT_LOAD_P(GenObj_rem_000b8e94_tmp4, value2->f_8);
    fvalue2 = GT_LOAD_P(GenObj_rem_GenObjNest_000b8e94_2, value2->f_4)->f_13ac;
    fvalue2 = fvalue2 + fvalue2;
    fvalue4 = ((fvalue * fvalue) - (entry2->f_6c4 * entry2->f_6c4)) / (fvalue4 + fvalue4);
    fvalue3 = fvalue2 * (-fvalue4);
    if (fvalue5 < fvalue3)
    {
      fvalue3 = fvalue5;
    }
    else
      if (fvalue3 < 0.0f)
    {
      fvalue3 = 0.0f;
    }
    fvalue4 = entry2->f_538 + (((fvalue2 * (entry2->f_6b4 - fvalue4)) + 0.05f) * 0.4f);
    if (1.0f < fvalue4)
    {
      fvalue4 = 1.0f;
    }
    else
      if (fvalue4 < 0.0f)
    {
      fvalue4 = 0.0f;
    }
    fvalue5 = fvalue3;
    if (((fvalue3 - fvalue4) <= 0.35f) && ((fvalue5 = fvalue4, (fvalue3 - fvalue4) < (-0.35f))))
    {
      fvalue5 = fvalue3;
    }
  }
  return fvalue5;
}
