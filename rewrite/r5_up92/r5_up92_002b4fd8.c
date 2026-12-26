/* GT PSP EBOOT 0x002b4fd8 - leaf helper */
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

void r5_up92_002b4fd8(GenObj_up92_arg0_9eba0d *object, s32 value2, s32 value3, s32 value4, float *object5, float *object6, float *object7)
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
  float fvalue7;
  if (value2 < 1)
  {
    fvalue3 = 0.0f;
    fvalue7 = 0.0f;
    fvalue6 = 0.0f;
    fvalue5 = 0.0f;
  }
  else
  {
    fvalue7 = 0.0f;
    offset2 = 0;
    fvalue3 = 0.0f;
    fvalue6 = 0.0f;
    fvalue5 = 0.0f;
    do
    {
      handle = GT_LOAD_P(void, object->f_0);
      fvalue4 = 0.0f;
      if (0 < value3)
      {
        offset = 0;
        fvalue = *handle;
        while (1)
        {
          offset = offset + 1;
          handle = (float *) (((u8 *) handle) + (value4 * 4));
          fvalue4 = gt_fpu_add(fvalue4, gt_fpu_mul(fvalue, fvalue));
          if (fvalue <= fvalue3)
          {
            fvalue3 = fvalue;
          }
          if (fvalue6 < fvalue)
          {
            fvalue6 = fvalue;
          }
          if (value3 == offset)
            break;
          fvalue = *handle;
        }

      }
      fvalue7 = gt_fpu_add(fvalue7, fvalue4);
      if (fvalue5 < fvalue4)
      {
        fvalue5 = fvalue4;
      }
      offset2 = offset2 + 1;
      object = ((void *) object) + 4;
    }
    while (value2 != offset2);
  }
  fvalue4 = gt_fpu_abs(fvalue6);
  if (gt_fpu_abs(fvalue6) < gt_fpu_abs(fvalue3))
  {
    fvalue4 = gt_fpu_abs(fvalue3);
  }
  *object5 = fvalue4;
  fvalue2 = gen_callee_077832_00345d7c(gt_fpu_div(fvalue5, gt_fpu_cvt_s_w(value3)));
  *object6 = fvalue2;
  if (object7 != 0)
  {
    fvalue2 = gen_callee_077832_00345d7c(gt_fpu_div(fvalue7, gt_fpu_cvt_s_w(value2 * value3)));
    *object7 = fvalue2;
  }
  return;
}

