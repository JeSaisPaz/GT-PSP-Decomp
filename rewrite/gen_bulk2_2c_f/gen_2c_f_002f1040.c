/* GT PSP EBOOT 0x002f1040 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f1040(float fvalue, float value2, float fvalue3, float value4, float fvalue5, float value6, float fvalue7, float value8)
{
  GenFrame_002f1040 frame;
  float *handle;
  s32 offset;
  float fvalue2;
  s32 state;
  float fvalue4;
  handle = &frame.f_50;
  fvalue3 = fvalue3 - fvalue;
  fvalue7 = fvalue7 - fvalue5;
  frame.f_50 = __builtin_fabsf(fvalue7) * 0.015625f;
  frame.f_4c[0] = __builtin_fabsf(fvalue3) * 0.015625f;
  if (frame.f_50 <= (__builtin_fabsf(fvalue3) * 0.015625f))
  {
    handle = frame.f_4c;
  }
  fvalue2 = (float) gen_callee_003621e8(*handle);
  state = (s32) fvalue2;
  fvalue7 = fvalue7 / ((float) state);
  if (0 < state)
  {
    offset = 0;
    do
    {
      fvalue4 = fvalue + (fvalue3 / ((float) state));
      offset = offset + 1;
      fvalue2 = fvalue5 + fvalue7;
      gen_callee_00351218(fvalue, value2, fvalue4, value4, fvalue5, value6, fvalue5 + fvalue7, value8);
      fvalue5 = fvalue2;
      fvalue = fvalue4;
    }
    while (state != offset);
  }
  return;
}
