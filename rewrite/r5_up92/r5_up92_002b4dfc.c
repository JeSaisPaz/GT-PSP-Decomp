/* GT PSP EBOOT 0x002b4dfc - leaf helper */
#include "r5_up92.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

float r5_up92_002b4dfc(GenObj_up92_arg0_39908a *object, s32 value2, s32 value3, s32 value4, float *object5, float *object6)
{
  GenObj_up92_002b4dfc_fval *entry;
  s32 offset;
  s32 offset2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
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
  if (value2 < 1)
  {
    fvalue17 = 0.0f;
    fvalue14 = 0.0f;
    fvalue18 = 0.0f;
  }
  else
  {
    fvalue17 = 0.0f;
    fvalue14 = 0.0f;
    fvalue18 = 0.0f;
    offset2 = 0;
    do
    {
      entry = GT_LOAD_P(GenObj_up92_002b4dfc_fval, object->f_0);
      fvalue16 = 0.0f;
      if (0 < (value3 >> 3))
      {
        offset = 0;
        do
        {
          fvalue13 = entry->f_0;
          fvalue2 = entry->f_4;
          fvalue5 = entry->f_8;
          fvalue15 = entry->f_c;
          fvalue11 = entry->f_10;
          fvalue = entry->f_14;
          fvalue6 = entry->f_18;
          fvalue12 = entry->f_1c;
          entry = ((void *) entry) + ((value4 * 8) * 4);
          fvalue3 = fvalue2;
          fvalue9 = fvalue13;
          if (fvalue2 <= fvalue13)
          {
            fvalue3 = fvalue13;
            fvalue9 = fvalue2;
          }
          fvalue7 = fvalue5;
          if (fvalue15 <= fvalue5)
          {
            fvalue7 = fvalue15;
          }
          if (fvalue7 <= fvalue9)
          {
            fvalue9 = fvalue7;
          }
          if (fvalue7 <= fvalue3)
          {
            fvalue7 = fvalue3;
          }
          fvalue3 = fvalue11;
          fvalue10 = fvalue;
          if (fvalue <= fvalue11)
          {
            fvalue3 = fvalue;
            fvalue10 = fvalue11;
          }
          fvalue8 = fvalue6;
          if (fvalue12 <= fvalue6)
          {
            fvalue8 = fvalue12;
          }
          if (fvalue8 <= fvalue3)
          {
            fvalue3 = fvalue8;
          }
          if (fvalue8 <= fvalue10)
          {
            fvalue8 = fvalue10;
          }
          if (fvalue9 <= fvalue17)
          {
            fvalue17 = fvalue9;
          }
          if (fvalue14 < fvalue7)
          {
            fvalue14 = fvalue7;
          }
          if (fvalue3 <= fvalue17)
          {
            fvalue17 = fvalue3;
          }
          if (fvalue14 < fvalue8)
          {
            fvalue14 = fvalue8;
          }
          offset = offset + 1;
          fvalue3 = gt_fpu_add(gt_fpu_add(gt_fpu_add(fvalue13, fvalue2), gt_fpu_add(fvalue5, fvalue15)), gt_fpu_add(gt_fpu_add(fvalue11, fvalue), gt_fpu_add(fvalue6, fvalue12)));
          fvalue16 = gt_fpu_add(fvalue16, gt_fpu_mul(fvalue3, fvalue3));
        }
        while ((value3 >> 3) != offset);
      }
      if (fvalue18 < fvalue16)
      {
        fvalue18 = fvalue16;
      }
      offset2 = offset2 + 1;
      object = ((void *) object) + 4;
    }
    while (value2 != offset2);
  }
  fvalue16 = gt_fpu_abs(fvalue14);
  if (gt_fpu_abs(fvalue14) < gt_fpu_abs(fvalue17))
  {
    fvalue16 = gt_fpu_abs(fvalue17);
  }
  *object5 = fvalue16;
  fvalue4 = gen_callee_077832_00345d7c(gt_fpu_div(fvalue18, gt_fpu_cvt_s_w(value3 << 3)));
  *object6 = fvalue4;
  return fvalue4;
}

