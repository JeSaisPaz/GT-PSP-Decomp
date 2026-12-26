/* GT PSP EBOOT 0x002ff448 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002ff448(u32 value, void *value2, u32 value3, void *value4, float *object5, float *object6)
{
  GenFrame_002ff448 frame;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  frame.f_50 = gen_callee_4e7fdc_003a8270(value, value3);
  gen_callee_2efd5c_003a8428(frame.f_68, (s32) frame.f_50, (s32) (((u64) frame.f_50) >> 0x20));
  fvalue = (float) gen_callee_90cfa6_003b7ec4(value2, value2);
  fvalue2 = (float) gen_callee_90cfa6_003b7ec4(value4, value4);
  fvalue3 = (float) gen_callee_f828ba_003b7ec4(value2, frame.f_68);
  fvalue4 = (float) gen_callee_f828ba_003b7ec4(value4, frame.f_68);
  if (fvalue == 0.0f)
  {
    *object5 = 0.0f;
    if (fvalue2 == 0.0f)
    {
      *object6 = 0.0f;
      return;
    }
    fvalue4 = GenDivF(fvalue4, fvalue2);
    if (fvalue4 < 0.0f)
    {
      fvalue4 = 0.0f;
    }
    else
      if (1.0f <= fvalue4)
    {
      fvalue4 = 1.0f;
    }
    *object6 = fvalue4;
    return;
  }
  if (fvalue2 == 0.0f)
  {
    fvalue = GenDivF(GenNegF(fvalue3), fvalue);
    if (fvalue < 0.0f)
    {
      fvalue = 0.0f;
    }
    else
      if (1.0f <= fvalue)
    {
      fvalue = 1.0f;
    }
    *object5 = fvalue;
    *object6 = 0.0f;
    return;
  }
  fvalue5 = (float) gen_callee_90cfa6_003b7ec4(value2, value4);
  fvalue6 = GenSubF(GenMulF(fvalue, fvalue2), GenMulF(fvalue5, fvalue5));
  if (fvalue6 == 0.0f)
  {
    *object5 = 0.0f;
  }
  else
  {
    fvalue6 = GenDivF(GenSubF(GenMulF(fvalue4, fvalue5), GenMulF(fvalue2, fvalue3)), fvalue6);
    if (fvalue6 < 0.0f)
    {
      fvalue6 = 0.0f;
    }
    else
      if (1.0f <= fvalue6)
    {
      fvalue6 = 1.0f;
    }
    *object5 = fvalue6;
  }
  fvalue7 = GenDivF(GenAddF(fvalue4, GenMulF(fvalue5, *object5)), fvalue2);
  *object6 = fvalue7;
  if (fvalue7 < 0.0f)
  {
    fvalue = GenDivF(GenNegF(fvalue3), fvalue);
    *object6 = 0.0f;
    if (0.0f <= fvalue)
    {
      if (fvalue < 1.0f)
      {
        *object5 = fvalue;
        return;
      }
      fvalue3 = 1.0f;
      goto label_1;
    }
  }
  else
  {
    if (fvalue7 <= 1.0f)
    {
      return;
    }
    fvalue = GenDivF(GenSubF(fvalue5, fvalue3), fvalue);
    *object6 = 1.0f;
    if (0.0f <= fvalue)
    {
      if (fvalue < 1.0f)
      {
        *object5 = fvalue;
        return;
      }
      fvalue3 = 1.0f;
      goto label_1;
    }
  }
  fvalue3 = 0.0f;
  label_1:
  *object5 = fvalue3;

  return;
}
