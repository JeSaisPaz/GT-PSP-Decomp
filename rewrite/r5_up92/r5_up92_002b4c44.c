/* GT PSP EBOOT 0x002b4c44 - leaf helper */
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

float r5_up92_002b4c44(float *object, GenObj_up92_arg1_9eba0d *object2, s32 value3, s32 value4, s32 value5, float *object6, float *object7)
{
  float *handle;
  s32 offset;
  s32 offset2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  if (value3 < 1)
  {
    fvalue4 = 0.0f;
    fvalue6 = 0.0f;
    fvalue5 = 0.0f;
  }
  else
  {
    fvalue4 = 0.0f;
    offset2 = 0;
    fvalue6 = 0.0f;
    fvalue5 = 0.0f;
    do
    {
      handle = GT_LOAD_P(void, object2->f_0);
      fvalue = 0.0f;
      if (0 < value4)
      {
        fvalue = 0.0f;
        offset = 0;
        fvalue2 = *handle;
        while (1)
        {
          offset = offset + 1;
          handle = (float *) (((u8 *) handle) + (value5 * 4));
          fvalue = gt_fpu_add(fvalue, gt_fpu_mul(fvalue2, fvalue2));
          if (fvalue2 <= fvalue4)
          {
            fvalue4 = fvalue2;
          }
          if (fvalue6 < fvalue2)
          {
            fvalue6 = fvalue2;
          }
          if (value4 == offset)
            break;
          fvalue2 = *handle;
        }

        fvalue = gt_fpu_mul(fvalue, 0.25f);
      }
      offset2 = offset2 + 1;
      object2 = ((void *) object2) + 4;
      fvalue = gt_fpu_add(fvalue, gt_fpu_mul(*object, 0.75f));
      *object = fvalue;
      fvalue5 = gt_fpu_add(fvalue5, fvalue);
      object = (float *) (((u8 *) object) + 4);
    }
    while (value3 != offset2);
  }
  fvalue = gt_fpu_abs(fvalue6);
  if (gt_fpu_abs(fvalue6) < gt_fpu_abs(fvalue4))
  {
    fvalue = gt_fpu_abs(fvalue4);
  }
  *object6 = fvalue;
  fvalue3 = gen_callee_077832_00345d7c(gt_fpu_div(fvalue5, gt_fpu_cvt_s_w(value3 * value4)));
  *object7 = fvalue3;
  return fvalue3;
}

