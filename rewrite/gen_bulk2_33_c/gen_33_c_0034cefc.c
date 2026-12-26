/* GT PSP EBOOT 0x0034cefc - leaf helper */
#include "gen_bulk2_33_c.h"

float gen_33_c_0034cefc(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5, float fvalue6, float fvalue7, float fvalue8, float *object9, float *object10, float *object11, float *object12, float *object13, float *object14, float *object15, float *object16, float *object17, float *object18, float *object19, float *object20, float *object21, float *object22, float *object23, float *object24, float fvalue25, float fvalue26, float fvalue27, float fvalue28, float fvalue29, float fvalue30, float fvalue31, float fvalue32)
{
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  float fvalue13;
  float fvalue14;
  float fvalue15;
  float fvalue16;
  float fvalue17;
  float fvalue18;
  float fvalue19;
  float fvalue20;
  float fvalue21;
  float fvalue22;
  fvalue17 = (fvalue27 * fvalue32) - (fvalue31 * fvalue28);
  fvalue13 = (fvalue * fvalue26) - (fvalue2 * fvalue25);
  fvalue12 = (fvalue32 * fvalue7) - (fvalue31 * fvalue8);
  fvalue16 = (fvalue * fvalue6) - (fvalue5 * fvalue2);
  fvalue11 = (fvalue28 * fvalue7) - (fvalue27 * fvalue8);
  fvalue20 = (fvalue * fvalue30) - (fvalue2 * fvalue29);
  fvalue18 = (fvalue5 * fvalue26) - (fvalue6 * fvalue25);
  fvalue14 = (fvalue32 * fvalue3) - (fvalue31 * fvalue4);
  fvalue22 = (fvalue28 * fvalue3) - (fvalue27 * fvalue4);
  fvalue19 = (fvalue5 * fvalue30) - (fvalue6 * fvalue29);
  fvalue21 = (fvalue25 * fvalue30) - (fvalue26 * fvalue29);
  fvalue15 = (fvalue8 * fvalue3) - (fvalue7 * fvalue4);
  fvalue9 = (((((fvalue16 * fvalue17) - (fvalue13 * fvalue12)) + (fvalue20 * fvalue11)) + (fvalue18 * fvalue14)) - (fvalue19 * fvalue22)) + (fvalue21 * fvalue15);
  if (fvalue9 != 0.0f)
  {
    fvalue10 = 1.0f / fvalue9;
    *object9 = fvalue10 * (((fvalue6 * fvalue17) + (fvalue30 * fvalue11)) - (fvalue26 * fvalue12));
    *object10 = fvalue10 * (((fvalue26 * fvalue14) - (fvalue30 * fvalue22)) - (fvalue2 * fvalue17));
    *object11 = fvalue10 * (((fvalue2 * fvalue12) + (fvalue30 * fvalue15)) - (fvalue6 * fvalue14));
    *object12 = fvalue10 * (((fvalue6 * fvalue22) - (fvalue26 * fvalue15)) - (fvalue2 * fvalue11));
    *object13 = fvalue10 * (((fvalue25 * fvalue12) - (fvalue5 * fvalue17)) - (fvalue29 * fvalue11));
    *object14 = fvalue10 * (((fvalue * fvalue17) + (fvalue29 * fvalue22)) - (fvalue25 * fvalue14));
    *object15 = fvalue10 * (((fvalue5 * fvalue14) - (fvalue29 * fvalue15)) - (fvalue * fvalue12));
    *object16 = fvalue10 * (((fvalue * fvalue11) + (fvalue25 * fvalue15)) - (fvalue5 * fvalue22));
    *object17 = fvalue10 * (((fvalue8 * fvalue21) - (fvalue28 * fvalue19)) + (fvalue32 * fvalue18));
    *object18 = fvalue10 * (((fvalue28 * fvalue20) - (fvalue4 * fvalue21)) - (fvalue32 * fvalue13));
    *object19 = fvalue10 * (((fvalue4 * fvalue19) - (fvalue8 * fvalue20)) + (fvalue16 * fvalue32));
    *object20 = fvalue10 * (((fvalue13 * fvalue8) - (fvalue18 * fvalue4)) - (fvalue16 * fvalue28));
    *object21 = fvalue10 * (((fvalue27 * fvalue19) - (fvalue7 * fvalue21)) - (fvalue31 * fvalue18));
    *object22 = fvalue10 * (((fvalue3 * fvalue21) - (fvalue27 * fvalue20)) + (fvalue31 * fvalue13));
    *object23 = fvalue10 * (((fvalue7 * fvalue20) - (fvalue3 * fvalue19)) - (fvalue16 * fvalue31));
    *object24 = fvalue10 * (((fvalue18 * fvalue3) - (fvalue13 * fvalue7)) + (fvalue16 * fvalue27));
  }
  return fvalue9;
}
